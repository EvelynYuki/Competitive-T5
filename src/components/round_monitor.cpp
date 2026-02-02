#include <std_include.hpp>

#include "round_monitor.hpp"

#include <loader/component_loader.hpp>

namespace round_monitor
{
	int round_number = 0;
	int step = 0;
	int offset = 0; // 0 = normal, 2 = moon
	uint8_t last_round_change = 0;

	bool first_round = false;

	namespace
	{
		scheduler::evaluation check_for_changes()
		{
			// not on a zombies map
			if (!game::is_zombies_map())
			{
				return scheduler::reschedule;
			}

			const auto is_moon = game::get_dvar_string("mapname") == "zombie_moon";
			const auto round_change = *game::CL_RoundChange;
			const auto x = *game::CL_XPos;

			if (round_change != last_round_change)
			{
				step++;

				// determine the offset
				if (step == 1)
				{
					offset = is_moon ? 2 : 0;
					round_number = 1;
				}

#ifdef CT5_DEBUG
				plugin::pluto()->logging()->info(std::format("step: {}", step));
#endif

				// round 1 can fuck itself
				const auto first_split_step = 2 + offset;
				if (round_number == 1 && first_split_step && !first_round)
				{
					component_loader::on_round_start();
					first_round = true;

#ifdef CT5_DEBUG
					plugin::pluto()->logging()->info("First round started");
#endif
				}

				// round ended
				const int round_end_step = 3 + offset;
				if (step == round_end_step)
				{
					component_loader::on_round_end();

#ifdef CT5_DEBUG
					plugin::pluto()->logging()->info(std::format("Round ended: {}", round_number));
#endif
				}

				const int split_step = 6 + offset;
				if (step == split_step)
				{
					// prevent false increments on moon
					if (offset == 2 && x > 13000.0f)
					{
						step = 0;
						last_round_change = round_change;
						return scheduler::reschedule;
					}
					else
					{
						round_number++;
						step = 2 + offset;
						component_loader::on_round_start();

#ifdef CT5_DEBUG
						plugin::pluto()->logging()->info(std::format("Round started: {}", round_number));
#endif
					}
				}
			}

			last_round_change = round_change;
			return scheduler::reschedule;
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			plugin::pluto()->scheduler()->every(
				check_for_changes,
				10,
				scheduler::thread::game
			);
		}

		void on_game_init() override
		{
			step = 0;
			offset = 0;
			round_number = 0;
			last_round_change = 0;
			first_round = false;
		}

		void on_game_shutdown() override
		{
			step = 0;
			offset = 0;
			round_number = 0;
			last_round_change = 0;
			first_round = false;
		}
	};
}

REGISTER_COMPONENT(round_monitor::component)
