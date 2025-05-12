#include <std_include.hpp>

#include "loader/component_loader.hpp"

#include <utils/finally.hpp>
#include <utils/hook.hpp>
#include <utils/io.hpp>
#include <utils/patch_ceg.hpp>

namespace t5m
{
	namespace
	{
		void wait_for_game_ready()
		{
			while (game::Dvar_GetInt("introscreen") == 0)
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
		try
		{
#if T5M_DEBUG == 1
			external_debug_console();
#endif

			// activate components
			if (!component_loader::activate(false))
			{
				throw std::runtime_error("Failed to activate components.");
			}

			// patch steam ceg functions that cause issues
			utils::ceg::patch();

			// unpack the components
			component_loader::post_unpack();
			wait_for_game_ready(); // wait til intro cutscene complete

			// load registered components
			if (!component_loader::post_load())
			{
				throw std::runtime_error("Component loader post load failed.");
			}
		}
		catch (std::exception& e)
		{
			SHOW_ERROR(e.what());
		}
	}
}