#include <std_include.hpp>

#include "game.hpp"

#include <utils/flags.hpp>
#include <utils/finally.hpp>

namespace game
{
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

	float get_str_width(const char* text, float scale)
	{
		float str_width = 0.0f;
		for (int i = 0; text[i] != '\0'; ++i)
		{
			str_width += 9.0f;
		}

		return str_width * scale;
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

	void draw_debug_text(const char* text, const char* font_name, float x, float y, const float color[4])
	{
		game::Font_s* real_font = game::R_RegisterFont(font_name, 1);
		game::ScreenPlacement* scrPlaceView = (game::ScreenPlacement*)0xC78DA0;
		game::ScreenPlacement* scrPlace = scrPlaceView;

		game::CG_DrawDevString(
			scrPlace,
			x,
			y,
			1.0f,
			1.0f,
			text,
			color,
			5,
			real_font
		);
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