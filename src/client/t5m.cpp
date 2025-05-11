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

		// check the header checksum of the binary
		// since multiplayer is not supported
		void check_binary_integrity()
		{
			if (!game::is_sp())
			{
				throw std::runtime_error(
					"This version of Black Ops is not supported!\n\n"
					"Please note that cracked versions and Multiplayer do not work with T5-Mod."
				);
			}
			LOG("We are running a valid SP binary.\n");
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
		auto start_time = std::chrono::high_resolution_clock::now();

#if T5M_DEBUG == 1
		external_debug_console();
#endif

		try
		{
			// print the version
			LOG(T5M_WATERMARK_BASE " build " T5M_VERSION);

			// activate components
			if (!component_loader::activate(false))
			{
				throw std::runtime_error("Failed to activate components.");
			}

			// check if this is sp
			check_binary_integrity();

			// patch steam ceg functions that cause issues
			utils::ceg::patch();

			// post unpack components
			component_loader::post_unpack();
			LOG("Component loader: post unpack successful!");

			// wait for the main menu to get fully loaded
			wait_for_game_ready();

			// load registered components
			if (!component_loader::post_load())
			{
				throw std::runtime_error("Component loader post load failed.");
			}
			LOG("Component loader: post load successful!");

			// tell how long init took
			auto init_time = std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::high_resolution_clock::now() - start_time);
			LOG("Initialization completed in %lld ms", init_time.count());
		}
		catch (std::exception& e)
		{
			SHOW_ERROR(e.what());
		}
	}
}