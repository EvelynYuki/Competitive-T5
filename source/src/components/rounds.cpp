#include <std_include.hpp>

#include "rounds.hpp"
#include "notifies.hpp"

namespace rounds
{
	int round_number = 1;

	namespace moon
	{
		bool at_nml = false;
		bool skip_round_start = true;
		bool skip_round_end = true;

		void reset()
		{
			at_nml = false;
			skip_round_start = true;
			skip_round_end = true;
		}
	}

	namespace cotd
	{
		bool director_attacked = false;

		void reset()
		{
			director_attacked = false;
		}
	}

	namespace
	{
		bool is_moon()
		{
			const auto mapname = game::get_map_name();
			return mapname == "zombie_moon";
		}

		bool is_cotd()
		{
			const auto mapname = game::get_map_name();
			return mapname == "zombie_coast";
		}

		void round_start()
		{
			// cotd
			if (is_cotd() && !cotd::director_attacked && !game::in_strat_tester())
			{
				return;
			}

			// moon
			if (is_moon() &&
				(moon::at_nml ||
					(moon::skip_round_start && (moon::skip_round_start = false, round_number > 1))))
			{
				return;
			}

			round_number++;
			component_loader::on_round_start();
		}

		void round_end()
		{
			// moon
			if (is_moon() &&
				(moon::at_nml ||
					(moon::skip_round_end && (moon::skip_round_end = false, true))))
			{
				return;
			}

			component_loader::on_round_end();
		}

		void enter_nml()
		{
			if (!is_moon())
			{
				return;
			}

			moon::at_nml = true;
		}

		void leave_nml()
		{
			if (!is_moon())
			{
				return;
			}

			moon::at_nml = false;
			moon::skip_round_start = true;
			moon::skip_round_end = true;
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			notifies::listen("start_of_round", round_start);
			notifies::listen("end_of_round", round_end);

			notifies::listen("director_spawn_zombies", []()
			{
				// this notify is sent every time a player
				// attacks george, so don't set it again
				if (cotd::director_attacked)
				{
					return;
				}

				cotd::director_attacked = true;
				round_start();
			});

			// moon specifics
			notifies::listen("enter_nml", enter_nml);
			notifies::listen("track_nml_time", leave_nml);
		}

		void on_game_init() override
		{
			round_number = 1;
			moon::reset();
			cotd::reset();
		}

		void on_game_shutdown() override
		{
			round_number = 1;
		}
	};
}

REGISTER_COMPONENT(rounds::component)
