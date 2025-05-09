#include <std_include.hpp>

#include "steam_imports.hpp"

#include "loader/component_loader.hpp"
#include "steam.hpp"

#include <utils/io.hpp>
#include <utils/hook.hpp>

namespace steam
{
	namespace imports
	{
		std::pair<void**, void*> g_original_import{};

		std::pair<void**, void*> patch_steam_import(const std::string& func, void* function)
		{
			static const ::utils::nt::library game{};

			// get the original function address
			const auto game_entry = game.get_iat_entry("steam_api.dll", func);
			if (!game_entry)
			{
				// commented out as it was probably for debugging
				//throw std::runtime_error("Import '" + func + "' not found!");
				return { nullptr, nullptr };
			}

			const auto original_import = game_entry; // save the original function pointer
			::utils::hook::set(game_entry, function); // hook the original
			return { game_entry, original_import }; // return IAT and original pointers
		}

		bool restart_app_if_necessary_stub()
		{
			// get the steam path from the registry
			const std::string steam_path = steam::SteamAPI_GetSteamInstallPath();

			// do we have steam installed even?
			if (steam_path.empty() || !::utils::io::file_exists(steam_path + "/steam.exe"))
			{
				SHOW_ERROR("Steam must be installed for the game to run. Please install Steam!");
				ShellExecuteA(nullptr, "open", "https://store.steampowered.com/about/", nullptr, nullptr, SW_SHOWNORMAL);
				TerminateProcess(GetCurrentProcess(), 1);
			}

			// patch shutdown function
			::utils::hook::set(g_original_import.first, g_original_import.second);
			patch_steam_import("SteamAPI_Shutdown", steam::SteamAPI_Shutdown);

			// post unpack components
			component_loader::post_unpack();

			// call our own restart function
			return steam::SteamAPI_RestartAppIfNecessary();
		}

		// patch steam_api functions
		void patch()
		{
			patch_steam_import("SteamAPI_RegisterCallResult", steam::SteamAPI_RegisterCallResult);
			//patch_steam_import("SteamAPI_Shutdown", steam::SteamAPI_Shutdown);
			patch_steam_import("SteamAPI_UnregisterCallback", steam::SteamAPI_UnregisterCallback);
			patch_steam_import("SteamAPI_UnregisterCallResult", steam::SteamAPI_UnregisterCallResult);
			patch_steam_import("SteamAPI_RunCallbacks", steam::SteamAPI_RunCallbacks);

			g_original_import = patch_steam_import("SteamAPI_RestartAppIfNecessary", restart_app_if_necessary_stub);

			patch_steam_import("SteamAPI_Init", steam::SteamAPI_Init);
			patch_steam_import("SteamApps", steam::SteamApps);
			patch_steam_import("SteamGameServer", steam::SteamGameServer);
			patch_steam_import("SteamGameServer_RunCallbacks", steam::SteamGameServer_RunCallbacks);
			patch_steam_import("SteamMasterServerUpdater", steam::SteamMasterServerUpdater);
			patch_steam_import("SteamGameServer_Init", steam::SteamGameServer_Init);
			patch_steam_import("SteamGameServer_Shutdown", steam::SteamGameServer_Shutdown);
			patch_steam_import("SteamNetworking", steam::SteamNetworking);
			patch_steam_import("SteamUserStats", steam::SteamUserStats);
			patch_steam_import("SteamAPI_RegisterCallback", steam::SteamAPI_RegisterCallback);
			patch_steam_import("SteamUtils", steam::SteamUtils);
			patch_steam_import("SteamUser", steam::SteamUser);
			patch_steam_import("SteamFriends", steam::SteamFriends);

			/*
				Imports from BlackOps.exe:

					8 SteamAPI_RegisterCallResult
					E SteamAPI_Shutdown
				   10 SteamAPI_UnregisterCallback
					F SteamAPI_UnregisterCallResult
					B SteamAPI_RunCallbacks
					A SteamAPI_RestartAppIfNecessary
					5 SteamAPI_Init
				   13 SteamApps
				   1B SteamGameServer
				   27 SteamGameServer_RunCallbacks
				   29 SteamMasterServerUpdater
				   25 SteamGameServer_Init
				   28 SteamGameServer_Shutdown
				   2C SteamNetworking
				   2F SteamUserStats
					9 SteamAPI_RegisterCallback
				   30 SteamUtils
				   2E SteamUser
				   1A SteamFriends
			*/
		}
	} // imports
} // steam