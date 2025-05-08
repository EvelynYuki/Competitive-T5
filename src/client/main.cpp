#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "loader/loader.hpp"

#include <utils/hook.hpp>
#include <utils/io.hpp>

#include <steam/steam.hpp>

namespace
{
	std::pair<void**, void*> g_original_import{};

	DECLSPEC_NORETURN void WINAPI exit_hook(const uint32_t code)
	{
		component_loader::pre_destroy();
		ExitProcess(code);
	}

	std::pair<void**, void*> patch_steam_import(const std::string& func, void* function)
	{
		static const utils::nt::library game{};

		const auto game_entry = game.get_iat_entry("steam_api.dll", func);
		if (!game_entry)
		{
			//throw std::runtime_error("Import '" + func + "' not found!");
			return { nullptr, nullptr };
		}

		const auto original_import = game_entry;
		utils::hook::set(game_entry, function);
		return { game_entry, original_import };
	}

	bool restart_app_if_necessary_stub()
	{
		const std::string steam_path = steam::SteamAPI_GetSteamInstallPath();
		if (steam_path.empty() || !::utils::io::file_exists(steam_path + "/steam.exe"))
		{
			game::show_error("Steam must be installed for the game to run. Please install Steam!");
			ShellExecuteA(nullptr, "open", "https://store.steampowered.com/about/", nullptr, nullptr, SW_SHOWNORMAL);
			TerminateProcess(GetCurrentProcess(), 1);
		}

		utils::hook::set(g_original_import.first, g_original_import.second);
		patch_steam_import("SteamAPI_Shutdown", steam::SteamAPI_Shutdown);

		// component_loader::post_unpack();
		return steam::SteamAPI_RestartAppIfNecessary();
	}


	void patch_imports()
	{
		patch_steam_import("SteamAPI_RegisterCallback", steam::SteamAPI_RegisterCallback);
		patch_steam_import("SteamAPI_RegisterCallResult", steam::SteamAPI_RegisterCallResult);
		patch_steam_import("SteamGameServer_Shutdown", steam::SteamGameServer_Shutdown);
		patch_steam_import("SteamGameServer_RunCallbacks", steam::SteamGameServer_RunCallbacks);
		patch_steam_import("SteamGameServer_GetHSteamPipe", steam::SteamGameServer_GetHSteamPipe);
		patch_steam_import("SteamGameServer_GetHSteamUser", steam::SteamGameServer_GetHSteamUser);
		patch_steam_import("SteamInternal_GameServer_Init", steam::SteamInternal_GameServer_Init);
		patch_steam_import("SteamAPI_UnregisterCallResult", steam::SteamAPI_UnregisterCallResult);
		patch_steam_import("SteamAPI_UnregisterCallback", steam::SteamAPI_UnregisterCallback);
		patch_steam_import("SteamAPI_RunCallbacks", steam::SteamAPI_RunCallbacks);
		patch_steam_import("SteamInternal_CreateInterface", steam::SteamInternal_CreateInterface);
		patch_steam_import("SteamAPI_GetHSteamUser", steam::SteamAPI_GetHSteamUser);
		patch_steam_import("SteamAPI_GetHSteamPipe", steam::SteamAPI_GetHSteamPipe);
		patch_steam_import("SteamAPI_Init", steam::SteamAPI_Init);
		//patch_steam_import("SteamAPI_Shutdown", steam::SteamAPI_Shutdown);
		g_original_import = patch_steam_import("SteamAPI_RestartAppIfNecessary", restart_app_if_necessary_stub);

		const utils::nt::library game{};
		utils::hook::set(game.get_iat_entry("kernel32.dll", "ExitProcess"), exit_hook);
		utils::hook::set(game.get_iat_entry("user32.dll", "SetProcessDPIAware"), set_process_dpi_aware_stub);
	}

	FARPROC load_process(const std::string& procname)
	{
		const auto proc = loader::load_binary(procname);

		auto* const peb = reinterpret_cast<PPEB>(__readfsdword(0x30));
		peb->Reserved3[1] = proc.get_ptr();
		static_assert(offsetof(PEB, Reserved3[1]) == 0x08);

		return FARPROC(proc.get_ptr() + proc.get_relative_entry_point());
	}

	void enable_dpi_awareness() {
		const utils::nt::library user32{ "user32.dll" };

		const auto set_dpi = 
			user32 
			? user32.get_proc<BOOL(WINAPI*)(DPI_AWARENESS_CONTEXT)>("SetProcessDpiAwarenessContext")
			: nullptr;

		if (set_dpi)
		{
			set_dpi(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
		}
	}
}

int main()
{
	FARPROC entry_point{};
	enable_dpi_awareness();

	try {
		const auto sp_binary = "BlackOps.exe";
		const auto mp_binary = "BlackOpsMP.exe";

		const auto sp_exists = utils::io::file_exists(sp_binary);
		const auto mp_exists = utils::io::file_exists(mp_binary);

		// look for the sp executable
		if (!sp_exists)
		{
			throw std::runtime_error(
				"Can't find a valid BlackOps.exe\n\n"
				"Make sure you put t5-mod.exe in your Black Ops installation folder."
			);
		}

		// look for the mp executable
		if ( !mp_exists )
		{
			throw std::runtime_error(
				"Can't find a valid BlackOpsMP.exe\n\n"
				"Make sure you put t5-mod.exe in your Black Ops installation folder and have Multiplayer installed."
			);
		}

		// potentially check the header checksums
		// so we don't have fake executables being loaded?

		// load only the sp binary into memory for now
		entry_point = load_process(mp_binary);
		if (!entry_point)
		{
			throw std::runtime_error("Unable to load SP binary into memory.");
		}
	}
	catch (std::exception& e)
	{
		SHOW_ERROR(e.what());
		return 1;
	}

	// start the game, calls entry
	return static_cast<int>(entry_point());
}

int __stdcall WinMain(HINSTANCE, HINSTANCE, PSTR, int)
{
	return main();
}