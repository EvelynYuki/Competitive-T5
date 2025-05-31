#include <std_include.hpp>

#include "loader/component_loader.hpp"

#include <utils/finally.hpp>
#include <utils/hook.hpp>
#include <utils/io.hpp>
#include "steam/patch_ceg.hpp"

namespace t5m
{
	enum gamemode
	{
		none,
		multiplayer,
		singleplayer
	};

	namespace
	{
		DECLSPEC_NORETURN void WINAPI exit_hook(const uint32_t code)
		{
			component_loader::pre_destroy();
			ExitProcess(code);
		}

		void wait_frontend_load()
		{
			while (game::GetDvarInt("introscreen") == 0)
			{
				Sleep(10);
			}
		}

		void external_debug_console()
		{
			/* external debug console */
			if (AllocConsole())
			{
				freopen("CONOUT$", "w", stdout);
				freopen("CONOUT$", "w", stderr);
				freopen("CONIN$", "r", stdin);
			}
			else
			{
				throw std::runtime_error("Failed to create external console.");
			}

			SetConsoleTitleA(T5M_CONSOLE_TITLE);
		}
	}

	void init()
	{
		const utils::nt::library game{};
		utils::hook::set(game.get_iat_entry("kernel32.dll", "ExitProcess"), exit_hook);

		try
		{
			// disable stdout buffering
			setvbuf(stdout, nullptr, _IONBF, 0);

#if T5M_DEBUG == 1
			external_debug_console();
#endif
			bool is_mp = *reinterpret_cast<int*>(0x401337) == 0x281488C0; // hah 1337

			if (is_mp)
			{
				throw std::runtime_error(
					"The Multiplayer version of Black Ops is not supported!\n\n"
					"If you wish to uninstall T5-Mod, verify the game's integrity on Steam."
				);
			}

			// activate components
			if (!component_loader::activate())
			{
				throw std::runtime_error("Failed to activate.");
			}

			// patch steam ceg functions that cause issues
			utils::ceg::patch();

			// load any components that can do stuff
			// before the game is fully loaded
			if (!component_loader::pre_load())
			{
				throw std::runtime_error("Pre load failed.");
			}

			// wait til intro cutscene complete
			wait_frontend_load();

			// load game fonts
			game::init_fonts();

			// load any components that need to wait
			// until after the game is fully loaded
			if (!component_loader::post_load())
			{
				throw std::runtime_error("Post load failed.");
			}
		}
		catch (std::exception& e)
		{
			SHOW_ERROR(e.what());
			ExitProcess(0);
		}
	}
}