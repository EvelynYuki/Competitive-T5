#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "loader/loader.hpp"

#include <utils/hook.hpp>
#include <utils/io.hpp>

namespace
{
	DECLSPEC_NORETURN void WINAPI exit_hook(const uint32_t code)
	{
#if T5M_DEBUG == 1
		std::string str = "Exit Code: " + std::to_string(code);
		SHOW_INFO(str.c_str());
#endif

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
		if (!mp_exists)
		{
			throw std::runtime_error(
				"Can't find a valid BlackOpsMP.exe\n\n"
				"Make sure you put t5-mod.exe in your Black Ops installation folder and have Multiplayer installed."
			);
		}

		// activate components
		if (!component_loader::activate(false))
		{
			return 1;
		}

		// load only the sp binary into memory for now
		entry_point = load_process(sp_binary);
		if (!entry_point)
		{
			throw std::runtime_error("Unable to load game binary into memory.");
		}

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