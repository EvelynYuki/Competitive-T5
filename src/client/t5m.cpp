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

		SetConsoleTitleA(T5M_CONSOLE_TITLE);
#endif

		// print the version real quick
		LOG(T5M_WATERMARK_BASE " build " T5M_VERSION);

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
					"Please note that cracked versions and Multiplayer do not work with T5-Mod."
				);
			}
			LOG("game::is_sp() passed");

			// pre load components
			if (!component_loader::pre_load())
			{
				throw std::runtime_error("Function component_loader::pre_load() failed.");
			}
			LOG("Components pre load success");

			// the game should be up now
			component_loader::post_unpack();
			LOG("Components post unpack success");

			auto pre_init_time = std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::high_resolution_clock::now() - start_time);
			LOG("Pre initialization completed in %lld ms", pre_init_time.count());

			// wait for bo1's main menu to get loaded
			wait_for_game_ready();

			// patch what we need to
			patch_imports();

			// load registered components
			if (!component_loader::post_load())
			{
				throw std::runtime_error("Function component_loader::post_load() failed.");
			}
			LOG("Components post load success");
		}
		catch (std::exception& e)
		{
			SHOW_ERROR(e.what());
		}

		auto post_init_time = std::chrono::duration_cast<std::chrono::milliseconds>(
			std::chrono::high_resolution_clock::now() - start_time);
		LOG("Post initialization completed in %lld ms", post_init_time.count());
	}
}