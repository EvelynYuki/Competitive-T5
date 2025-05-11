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

		void pre_init(auto start_time)
		{
			// activate components
			if (!component_loader::activate(false))
			{
				throw std::runtime_error("Failed to activate components.");
			}

			// check the header checksum of the binary
			// for now multiplayer is not supported
			if (!game::is_sp())
			{
				throw std::runtime_error(
					"This version of Black Ops is not supported!\n\n"
					"Please note that cracked versions and Multiplayer do not work with T5-Mod."
				);
			}
			LOG("We are running a valid SP binary.");

			// pre load components
			if (!component_loader::pre_load())
			{
				throw std::runtime_error("Component loader pre load failed.");
			}

			// the game should be up now
			component_loader::post_unpack();

			// tell how long pre init took
			auto pre_init_time = std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::high_resolution_clock::now() - start_time);
			LOG("Pre init completed in %lld ms", pre_init_time.count());
		}

		void post_init(auto start_time)
		{
			// patch steam ceg functions that cause issues
			utils::ceg::patch();

			// load registered components
			if (!component_loader::post_load())
			{
				throw std::runtime_error("Component loader post load failed.");
			}
			LOG("Component loader post load success!");

			// tell how long post init took
			auto post_init_time = std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::high_resolution_clock::now() - start_time);
			LOG("Post initialization completed in %lld ms", post_init_time.count());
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

		// print the version
		LOG(T5M_WATERMARK_BASE " build " T5M_VERSION);

		try
		{
			pre_init(start_time);
			wait_for_game_ready();
			post_init(start_time);
		}
		catch (std::exception& e)
		{
			SHOW_ERROR(e.what());
		}
	}
}