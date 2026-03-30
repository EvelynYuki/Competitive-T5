#include <std_include.hpp>

#ifndef CT5_LITE

#include "sound_monitor.hpp"

namespace round_change
{
	int round_number = 1;

	namespace
	{
		bool on_round_start_snd(game::SndStartAliasInfo* info)
		{
			auto start_delay = 0;
			const auto* alias = info->alias->name;
			const auto is_dogs = std::strcmp(alias, "mus_zombie_dog_start") == 0;
			const auto is_monkeys = std::strcmp(alias, "zmb_ape_intro_sonicboom_fnt") == 0;
			const auto is_first_round = round_number == 1;

			// each one has a different starting time
			if (is_first_round)
			{
				start_delay = 7300;
			}
			else if (is_dogs)
			{
				start_delay = 0;
			}
			else if (is_monkeys)
			{
				start_delay = 1500;
			}
			else
			{
				start_delay = 2500;
			}

			round_number++;
			plugin::get()->get_interface()->scheduler()->delay(
				component_loader::on_round_start,
				start_delay,
				scheduler::thread::game
			);

			return false;
		}

		bool on_round_end_snd([[maybe_unused]] game::SndStartAliasInfo* info)
		{
			component_loader::on_round_end();
			return false;
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			// round starts
			sound_monitor::listen("mus_zombie_round_start",			on_round_start_snd);
			sound_monitor::listen("mus_zombie_dog_start",			on_round_start_snd);
			sound_monitor::listen("zmb_ape_intro_sonicboom_fnt",	on_round_start_snd);

			// round end sounds
			sound_monitor::listen("mus_zombie_round_over",			on_round_end_snd);
			sound_monitor::listen("mus_zombie_dog_end",				on_round_end_snd);
			sound_monitor::listen("zmb_vox_pentann_thiefend_bad",	on_round_end_snd);
			sound_monitor::listen("zmb_vox_pentann_thiefend_good",	on_round_end_snd);
		}

		void on_game_init() override
		{
			round_number = 1;
		}

		void on_game_shutdown() override
		{
			round_number = 1;
		}
	};
}

REGISTER_COMPONENT(round_change::component)

#endif
