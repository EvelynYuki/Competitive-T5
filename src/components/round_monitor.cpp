#include <std_include.hpp>

#include "round_monitor.hpp"

#include <loader/component_loader.hpp>

namespace round_monitor
{
	int round_number = 0;
	int step = 0;
	int offset = 0; // 0 = normal, 2 = moon
	uint8_t last_round_change = 0;

	namespace
	{
		scheduler::evaluation check_for_changes()
		{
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

				// round ended
				const int round_end_step = 3 + offset;
				if (step == round_end_step)
				{
					component_loader::on_round_end();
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
		}

		void on_game_shutdown() override
		{
			step = 0;
			offset = 0;
			round_number = 0;
			last_round_change = 0;
		}
	};
}

REGISTER_COMPONENT(round_monitor::component)
