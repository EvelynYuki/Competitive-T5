#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/monitors/sound_monitor.hpp>
#include <plugin.hpp>

#include <utils/string.hpp>

namespace periodic_flash
{
	namespace
	{
		using clock = std::chrono::system_clock;
		using namespace std::chrono_literals;

		constexpr auto FLASH_INTERVAL = 5h;
		std::chrono::time_point<clock> next_flash_time;

		void flash()
		{
			game::Cbuf_AddText(0, "flashScriptHashes 1\n");
		}

		void reset_timer()
		{
			next_flash_time = clock::now() + FLASH_INTERVAL;
		}

		bool should_flash()
		{
			return clock::now() >= next_flash_time;
		}

		void on_round_end()
		{
			if (!should_flash())
			{
				return;
			}

			reset_timer();
			flash();
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			// theres 4 total round end sounds here
			sound_monitor::add_listener("mus_zombie_round_over", on_round_end);
			sound_monitor::add_listener("mus_zombie_dog_end", on_round_end);
			sound_monitor::add_listener("zmb_vox_pentann_thiefend_bad", on_round_end);
			sound_monitor::add_listener("zmb_vox_pentann_thiefend_good", on_round_end);

			// reset the timer when we restart
			plugin::pluto()->callbacks()->on_game_init(
				[]([[maybe_unused]] int level_time, [[maybe_unused]] int restart)
				{
					reset_timer();
				}
			);

			// reset the timer when we quit out
			plugin::pluto()->callbacks()->on_game_shutdown(
				[]([[maybe_unused]] int freeing_scripts)
				{
					reset_timer();
				}
			);

			// reset on startup to populate the timer
			reset_timer();
		}
	};
}

REGISTER_COMPONENT(periodic_flash::component)