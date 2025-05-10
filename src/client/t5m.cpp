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
		void patch_imports()
		{
			// patch steam ceg functions that cause issues
			utils::ceg::patch();
		}

		void wait_for_game_ready()
		{
			while (game::Dvar_GetInt("introscreen") == 0)
			{
				Sleep(10);
			}
		}
	}

	void init()
	{
		auto start_time = std::chrono::high_resolution_clock::now();

#if T5M_DEBUG == 1
		/* external debug console */
		if (AllocConsole()) {
			freopen("CONOUT$", "w", stdout);
			freopen("CONOUT$", "w", stderr);
			freopen("CONIN$", "r", stdin);
		}
		else {
			throw std::runtime_error("Failed to create external console.");
		}

		// set the title
		std::string title = "T5-Mod Console";
		SetConsoleTitleA(title.c_str());
#endif

		LOG("starting T5-Mod initialization.");

		try {
			// activate components
			if (!component_loader::activate(false))
			{
				throw std::runtime_error("Failed to activate components.");
			}
			LOG("component_loader::activate() success");

			// check the header checksum of the binary
			// for now multiplayer is not supported
			if (!game::is_sp())
			{
				throw std::runtime_error(
					"This version of Black Ops is not supported!\n\n"
					"Please note that cracked versions do not work with T5-Mod."
				);
			}
			LOG("game::is_sp() passed");

			// pre load components
			if (!component_loader::pre_load())
			{
				throw std::runtime_error("Failed to pre load components.");
			}
			LOG("component_loader::pre_load() success");

			// just wait
			wait_for_game_ready();
			LOG("game is ready");

			// patch what we need to
			patch_imports();
			LOG("patched imports");

			// load registered components
			if (!component_loader::post_load())
			{
				throw std::runtime_error("Failed to load components.");
			}
			LOG("component_loader::post_load() success");
		}
		catch (std::exception& e)
		{
			SHOW_ERROR(e.what());
		}

		auto end_time = std::chrono::high_resolution_clock::now();
		auto init_time = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
		LOG("initialized in %lld ms", init_time.count());
	}
}