#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "loader/loader.hpp"
#include "game/game.hpp"

#include "steam/steam_imports.hpp"

#include <utils/hook.hpp>
#include <utils/io.hpp>
#include <utils/patch_ceg.hpp>

namespace
{
	DECLSPEC_NORETURN void WINAPI exit_hook(const uint32_t code)
	{
		component_loader::pre_destroy();
		ExitProcess(code);
	}

	BOOL set_process_dpi_aware_stub()
	{
		component_loader::post_unpack();
		return SetProcessDPIAware();
	}

	void patch_imports()
	{
		// patch steam ceg functions that cause issues
		utils::ceg::patch();

		// hook steam functions, required for the game to open
		steam::imports::patch();

		// setup some hooks
		const utils::nt::library game{};
		utils::hook::set(game.get_iat_entry("kernel32.dll", "ExitProcess"), exit_hook);
		utils::hook::set(game.get_iat_entry("user32.dll", "SetProcessDPIAware"), set_process_dpi_aware_stub);
	}

	FARPROC load_process(const std::string& procname)
	{
		// load the binary file into memory
		const auto proc = loader::load_binary(procname);

		// get the process environment block (peb) from a special cpu register
		auto* const peb = reinterpret_cast<PPEB>(__readfsdword(0x30));

		// save the binary's base pointer in the peb (using a reserved field)
		peb->Reserved3[1] = proc.get_ptr();

		// check that the reserved field has the expected offset
		static_assert(offsetof(PEB, Reserved3[1]) == 0x08);

		// return the address of the binary's entry point
		return FARPROC(proc.get_ptr() + proc.get_relative_entry_point());
	}

	// enable dpi awareness:
	// this setting allows the application to properly adjust its display on high-dpi screens.
	// in other words, it helps the app render text and images sharply at the right size on monitors
	// with varying resolutions and scaling settings.
	void enable_dpi_awareness()
	{
		// Load system settings related to screen resolution
		const utils::nt::library user32{ "user32.dll" };

		// Find the function that adjusts resolution scaling
		const auto set_dpi = user32
			? user32.get_proc<BOOL(WINAPI*)(DPI_AWARENESS_CONTEXT)>("SetProcessDpiAwarenessContext")
			: nullptr;

		// If found, use it to improve display clarity
		if (set_dpi)
		{
			set_dpi(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
		}
	}
}

int main()
{
#if T5M_DEBUG == 1
	/* external debug console */
	if (AllocConsole()) {
		freopen("CONOUT$", "w", stdout);
		freopen("CONOUT$", "w", stderr);
		freopen("CONIN$", "r", stdin);
	}
	else {
		return 1;
	}

	// set the title
	std::string title = "T5-Mod r" T5M_VERSION;
	SetConsoleTitleA(title.c_str());
#endif

	FARPROC entry_point{};
	enable_dpi_awareness();

	try {
		const auto sp_binary = "BlackOps.exe";
		const auto mp_binary = "BlackOpsMP.exe";
		const auto game_binary = sp_binary; // swappable for debugging purposes

		const auto sp_exists = utils::io::file_exists(sp_binary);
		//const auto mp_exists = utils::io::file_exists(mp_binary);

		// look for both game executables
		if (!sp_exists/* || !mp_exists*/)
		{
			throw std::runtime_error(
				"Can't find a valid BlackOps.exe or BlackOpsMP.exe\n\n"
				"Make sure you put t5-mod.exe in your Black Ops installation folder and have Multiplayer installed."
			);
		}

		// activate components
		if (!component_loader::activate(false))
		{
			return 1;
		}

		LOG("Components activated.");

		// load only the sp binary into memory for now
		entry_point = load_process(game_binary);
		if (!entry_point)
		{
			throw std::runtime_error("Unable to load game binary into memory.");
		}

		// check the header checksum of the binary
		// for now multiplayer is not supported
		if (!game::is_sp())
		{
			throw std::runtime_error("This version of Black Ops is not supported!\n\nPlease note that cracked versions do not work with T5-Mod.");
		}

		LOG("Loaded game binary successfully.");

		// patch any imports that we need to
		patch_imports();
		
		// call post load for components
		if (!component_loader::post_load())
		{
			return 1;
		}
	}
	catch (std::exception& e)
	{
		SHOW_ERROR(e.what());
		return 1;
	}

	// start the game's entry point
	return static_cast<int>(entry_point());
}

int __stdcall WinMain(HINSTANCE, HINSTANCE, PSTR, int)
{
	return main();
}