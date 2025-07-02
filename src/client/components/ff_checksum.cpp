#include <std_include.hpp>

#include "ff_checksum.hpp"
#include "loader/component_loader.hpp"
#include <utils/string.hpp>

// patch prevention
namespace ff_checksum
{
	std::string loaded_ff_list = "";
	std::string loaded_checksum = "";

	namespace
	{
		static std::string to_hex8(uint32_t v) {
			char b[9];
			snprintf(b, sizeof(b), "%08X", v);
			return std::string(b);
		}

		uint32_t crc32(const uint8_t* d, size_t n)
		{
			static uint32_t T[256] = {};

			if (!T[1])
			{
				for (uint32_t i = 0; i < 256; ++i)
				{
					uint32_t c = i;
					for (int j = 0; j < 8; ++j)
						c = (c & 1) ? 0xEDB88320U ^ (c >> 1) : c >> 1;
					
					T[i] = c;
				}
			}

			uint32_t c = ~0U;
			while (n--)
			{
				c = T[(c ^ *d++) & 0xFF] ^ (c >> 8);
			}

			return ~c;
		}

		void(__cdecl* o_SV_SpawnServer)(const char* server, int mapIsPreloaded, int savegame);
		void hk_SV_SpawnServer(const char* server, int mapIsPreloaded, int savegame)
		{
			loaded_ff_list = "";
			loaded_checksum = "0x00000000";
			o_SV_SpawnServer(server, mapIsPreloaded, savegame);
		}
	}

	void process_fastfile(const char* fastfile) {
		// add the file
		loaded_ff_list += fastfile;

		// hash the list
		uint32_t h2 = crc32(
			(const uint8_t*)loaded_ff_list.c_str(),
			loaded_ff_list.size()
		);

		// set the checksum
		loaded_checksum = "0x" + to_hex8(h2);
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			o_SV_SpawnServer = reinterpret_cast<decltype(o_SV_SpawnServer)>(
				Detours::X86::DetourFunction(0x50F030, (uintptr_t)&hk_SV_SpawnServer)
			);
		}
	};
}

REGISTER_COMPONENT(ff_checksum::component)