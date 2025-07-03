#include <std_include.hpp>

#include "ff_checksum.hpp"
#include "loader/component_loader.hpp"
#include <utils/string.hpp>
#include <utils/hash.hpp>

// patch prevention
namespace ff_checksum
{
	std::string loaded_ff_list = "";
	std::string loaded_checksum = "";

	namespace
	{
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

		// hash the current ff list
		loaded_checksum = utils::hash::hash_string(loaded_ff_list);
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