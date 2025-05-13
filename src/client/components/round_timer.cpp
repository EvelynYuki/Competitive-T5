#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/string.hpp>

// round timer
namespace round_timer
{
	namespace
	{
		int round_number = 0;
		int lastRoundChange = -1;
		int count = 0;
		bool first_round = true;

		void update_round_timer()
		{
			if (*game::G_MapID == 5 || *game::G_MapID == 0 || *game::G_MapID == -1)
			{
				return;
			}

			byte roundChange = *game::RoundChanging;
			int round = (int)roundChange;

			if (round != lastRoundChange)
			{
				lastRoundChange = round;

				if (round == 255)
				{
					count++;

					if (count == 1)
					{
						round_number++;

						if (!first_round)
						{
							LOG("new round: %i", round_number);
							// reset the current round timer
							LOG("reset round timer");
						}
						// this else statement is for printing only, remove later
						else
						{
							LOG("starting round 1");
						}

						// wait til the round number is visible
						Sleep(1);
						LOG("starting round timer");
					}
					else if (count == 2 || first_round)
					{
						LOG("pausing round timer");
						first_round = false;
						count = 0;
					}
				}
			}
		}
	}

	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			scheduler::loop(update_round_timer, scheduler::async);
		}
	};
}

REGISTER_COMPONENT(round_timer::component)