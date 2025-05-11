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

	struct Font_s* __cdecl R_RegisterFont(const char* name, int imageTrack)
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
}