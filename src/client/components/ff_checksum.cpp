#include <std_include.hpp>

#include "ff_checksum.hpp"
#include "loader/component_loader.hpp"
#include <utils/string.hpp>
#include <utils/hash.hpp>

// patch prevention
namespace ff_checksum
{
	std::string fastfiles_loaded = "";
	std::string list_checksum = "";

	namespace
	{
		void reset_checksum()
		{
			fastfiles_loaded = "";
			list_checksum = "0x00000000";
		}

		void update_checksum()
		{
			const char* fastfile = *game::g_fileName;
			fastfiles_loaded += fastfile;
			list_checksum = utils::hash::hash_string(fastfiles_loaded);
		}

		void(__cdecl* o_SV_SpawnServer)(const char* server, int mapIsPreloaded, int savegame);
		void hk_SV_SpawnServer(const char* server, int mapIsPreloaded, int savegame)
		{
			reset_checksum();
			o_SV_SpawnServer(server, mapIsPreloaded, savegame);
		}

		void(__cdecl* o_Load_XAssetListCustom)();
		void hk_Load_XAssetListCustom()
		{
			update_checksum();
			o_Load_XAssetListCustom();
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// hook for when a fastfile is loaded
			o_Load_XAssetListCustom = reinterpret_cast<decltype(o_Load_XAssetListCustom)>(
				Detours::X86::DetourFunction(0x7A25C0, (uintptr_t)&hk_Load_XAssetListCustom)
			);

			// hook for when a map is loaded
			o_SV_SpawnServer = reinterpret_cast<decltype(o_SV_SpawnServer)>(
				Detours::X86::DetourFunction(0x50F030, (uintptr_t)&hk_SV_SpawnServer)
			);
		}
	};
}

REGISTER_COMPONENT(ff_checksum::component)