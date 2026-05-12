#include <std_include.hpp>

#include "rounds.hpp"
#include "callbacks.hpp"

namespace components::rounds
{
	int round_number = 0;

	namespace moon
	{
		bool at_nml = false;
		bool initial_nml_leave = false;
		bool skip_teleport_start = false;
		bool skip_teleport_end = false;

		void reset()
		{
			at_nml = false;
			initial_nml_leave = false;
			skip_teleport_start = false;
			skip_teleport_end = false;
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
			if (is_moon() && (moon::at_nml || moon::skip_teleport_start))
			{
#ifdef NML_STATE_PRINTS
				LOG_WARN("Skipped round start");
#endif

				moon::skip_teleport_start = false;
				return;
			}

			component_loader::on_round_start();
		}

		void round_end()
		{
			// moon
			if (is_moon() && (moon::at_nml || moon::skip_teleport_end))
			{
#ifdef NML_STATE_PRINTS
				LOG_WARN("Skipped round end");
#endif

				moon::skip_teleport_end = false;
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

#ifdef NML_STATE_PRINTS
			LOG_WARN("enter_nml");
#endif

			if (!moon::initial_nml_leave)
			{
				moon::at_nml = true;

#ifdef NML_STATE_PRINTS
				LOG_WARN("Set at_nml to 1 (should only do this twice here)");
#endif
			}
			else
			{
				moon::at_nml = !moon::at_nml;

#ifdef NML_STATE_PRINTS
				LOG_WARN("Inverted at_nml to {}", moon::at_nml);
#endif

				if (!moon::at_nml)
				{
					moon::skip_teleport_start = true;
					moon::skip_teleport_end = true;
				}
			}
		}

		void leave_nml()
		{
			if (!is_moon())
			{
				return;
			}

#ifdef NML_STATE_PRINTS
			LOG_WARN("leave_nml");
#endif

			if (moon::initial_nml_leave)
			{
				return;
			}

#ifdef NML_STATE_PRINTS
			LOG_WARN("Setting at_nml to 0");
#endif

			moon::at_nml = false;
			moon::initial_nml_leave = true;
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			callbacks::on_gsc_notify("between_round_over", []
			{
				round_number++;
			});
			callbacks::on_gsc_notify("start_of_round", round_start);
			callbacks::on_gsc_notify("end_of_round", round_end);

			callbacks::on_gsc_notify("director_spawn_zombies", []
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
			callbacks::on_gsc_notify("enter_nml", enter_nml);
			callbacks::on_gsc_notify("track_nml_time", leave_nml);
		}

		void on_game_init() override
		{
			round_number = 0;

			moon::reset();
			cotd::reset();

			if (is_moon())
			{
				moon::at_nml = true;
			}
		}

		void on_game_shutdown() override
		{
			round_number = 0;

			moon::reset();
			cotd::reset();
		}
	};
}

REGISTER_COMPONENT(components::rounds::component)
