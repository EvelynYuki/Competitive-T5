#include <std_include.hpp>

#include "steam_imports.hpp"

namespace steam
{
	namespace imports
	{
		bool restart_app_if_necessary_stub()
		{

		}

		std::pair<void**, void*> patch_steam_import(const std::string& func, void* function)
		{

		}

		void patch()
		{
			/*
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