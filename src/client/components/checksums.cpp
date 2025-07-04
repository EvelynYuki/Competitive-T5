#include <std_include.hpp>

#include "checksums.hpp"
#include "loader/component_loader.hpp"
#include <utils/string.hpp>
#include <utils/hash.hpp>

// patch prevention
namespace checksums
{
	std::string checksums_list = "";
	std::string overall_checksum = "";

	namespace
	{
		void reset_checksum()
		{
			checksums_list = "";
			overall_checksum = "0x00000000";
		}

		void update_checksums()
		{
			const std::string checksum_before_update = overall_checksum;
			const std::string fastfile = std::string(*game::g_fileName) + ".ff";
			const std::filesystem::path zone_dir = "zone";

			// attempt to find the file they're loading, it can only be in the zone folder
			try
			{
				for (const auto& entry : std::filesystem::recursive_directory_iterator(zone_dir))
				{
					// if its not a file then ignore it
					if (!entry.is_regular_file())
					{
						continue;
					}

					// get the checksum of the file and add it to the list
					const std::string filename = entry.path().filename().string();
					if (utils::string::to_lower(filename) == utils::string::to_lower(fastfile))
					{
						const std::string path = entry.path().string();
						checksums_list += utils::hash::hash_file(path);
						break;
					}
				}
			}
			catch (const std::exception& e)
			{
				game::Com_PrintError(1, "Failed to search for fastfile: %s\n", e.what());
			}

			overall_checksum = utils::hash::hash_string(checksums_list);

#if T5M_VERSION_TYPE == T5M_DEBUG
			if (checksum_before_update != overall_checksum)
			{
				game::Com_Printf(1, "Updated overall checksum.\n");
			}
#endif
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
			update_checksums();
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

REGISTER_COMPONENT(checksums::component)