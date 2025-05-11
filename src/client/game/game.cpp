#include <std_include.hpp>

#include "game.hpp"

#include <utils/flags.hpp>
#include <utils/finally.hpp>

namespace game
{
	namespace
	{
		const utils::nt::library& get_host_library()
		{
			static const auto host_library = []
			{
				utils::nt::library host{};
				if (!host || host == utils::nt::library::get_by_address(get_base))
				{
					throw std::runtime_error("Invalid host application");
				}

				return host;
			}();

			return host_library;
		}
	}

	size_t get_base()
	{
		static const auto base = reinterpret_cast<size_t>(get_host_library().get_ptr());
		return base;
	}

	DWORD get_header_checksum()
	{
		return get_host_library().get_optional_header()->CheckSum;
	}

	bool is_sp()
	{
		return get_header_checksum() == 0x7C47D5;
	}

	Font_s* __cdecl R_RegisterFont(const char* name, int imageTrack)
	{
		if (Dvar_GetInt("useFastFile") == 1)
		{
			return R_RegisterFont_FastFile(name, imageTrack);
		}
		else
		{
			return R_RegisterFont_LoadObj(name, imageTrack);
		}
	}

	void draw_text(const char* text, const char* font_name, float x, float y,
		float scale, const float color[4], bool shadow)
	{
		game::Font_s* font = game::R_RegisterFont(font_name, 1);

		if (!font)
		{
			throw std::runtime_error("Font \"" + std::string(font_name) + "\" was invalid.");
		}

		// draw normal text
		game::R_AddCmdDrawText(
			text,
			std::numeric_limits<int>::max(),
			font,
			x,
			y * scale,
			scale,
			scale,
			0.0,
			color,
			0
		);

		// draw text shadow
		if (shadow)
		{
			float color[4] = { 0.0f, 0.0f, 0.0f, 0.1f };
			game::R_AddCmdDrawText(
				text,
				std::numeric_limits<int>::max(),
				font,
				x + 1,
				(y * scale) + 1,
				scale,
				scale,
				0.0,
				color,
				0
			);
		}
	}

	int get_free_variables()
	{
		int offset = 0x60000;
		DWORD base_address = *reinterpret_cast<DWORD*>(SCR_VAR_PUB_ADDY);

		if (base_address)
		{
			DWORD entry_address = base_address + offset + 0x18;
			int free_variables = 0;

			for (int i = 0; i < 0xfffd; ++i)
			{
				unsigned int variable_value_w = *reinterpret_cast<unsigned int*>(entry_address);
				unsigned char variable_value_w_lsb = variable_value_w & 0xff;

				if ((variable_value_w_lsb & 0x60) == VAR_STAT_FREE)
				{
					++free_variables;
				}

				entry_address += 0x10;
			}

			return free_variables;
		}
		return -1;
	}
}