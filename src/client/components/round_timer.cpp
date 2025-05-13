#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/string.hpp>

// round timer
namespace round_timer
{
	namespace
	{
		int lastRoundChange = -1; // stores the last round change value
		int count = 0; // round changes counter, i assume thats the round number alpha
		bool first_round = true; // this is round 1 specifics
		bool paused = false; // is the timer paused or not?
		int seconds = 0; // the total seconds
		bool initial_pause = true; // wait til round 1 "starts"

		std::string get_round_time()
		{
			int secs = seconds;

			if (secs == 0) {
				return "0";
			}

			auto round_time = static_cast<int64_t>(secs) * 500000LL;
			auto ms = round_time / 10000;

			int hours = static_cast<int>(ms / (1000 * 60 * 60));
			int minutes = static_cast<int>((ms % (1000 * 60 * 60)) / (1000 * 60));
			int seconds = static_cast<int>((ms % (1000 * 60)) / 1000);

			char buffer[16];
			if (hours > 0)
			{
				sprintf_s(buffer, "%d:%02d:%02d", hours, minutes, seconds);
			}
			else if (minutes > 0)
			{
				sprintf_s(buffer, "%d:%02d", minutes, seconds);
			}
			else
			{
				sprintf_s(buffer, "%d", seconds);
			}

			return std::string(buffer);
		}

		std::string get_round_ms()
		{
			int secs = seconds;

			if (secs == 0)
			{
				return "00";
			}

			auto round_time = static_cast<int64_t>(secs) * 500000LL;
			auto ms = round_time / 10000;
			int milliseconds = static_cast<int>((ms % 1000) / 10); // Two digits

			char buffer[8];
			sprintf_s(buffer, "%02d", milliseconds);
			return std::string(buffer);
		}

		void on_game_restart()
		{
			lastRoundChange = -1;
			count = 0;
			first_round = true;
			paused = false;
			seconds = 0;
			initial_pause = true;
		}

		void update_round_timer()
		{
			// dont do anything on the main menu or invalid maps
			if (*game::G_MapID == 5 || *game::G_MapID == 0 || *game::G_MapID == -1)
			{
				return;
			}

			// not doing moon because nml causes too many problems
			// also it crashes when you game over for some reason?
			if (*game::G_MapID == 163)
			{
				int cg_drawRoundTimer = game::Dvar_GetInt("cg_drawRoundTimer");
				if (cg_drawRoundTimer == 1)
				{
					game::Dvar_SetInt("cg_drawRoundTimer", 0);
				}
				return;
			}

			// handle restarts
			if (*game::G_LevelTime == 0)
			{
				on_game_restart();
			}

			// pause the timer when the game is paused
			// this does cause the timer to not pause between rounds
			// like we wanted
			paused = game::Dvar_GetInt("cl_paused") == 1;

			if (initial_pause)
			{
				paused = true;
			}

			// only increment total seconds if the timer is not paused.
			if (!paused)
			{
				seconds++;
			}

			// read the round change value
			byte roundChange = *game::RoundChange;
			int round = (int)roundChange; // convert to an int

			if (round != lastRoundChange)
			{
				lastRoundChange = round;

				if (round == 255)
				{
					initial_pause = false;
					count++;

					if (count == 1)
					{
						if (!first_round)
						{
							seconds = 0;
						}

						// wait til the round number is visible
						Sleep(1000);
						paused = false;
					}
					else if (count == 2 || first_round)
					{
						// pause between rounds
						// lets them see their actual round time
						paused = true;
						first_round = false;
						count = 0;
					}
				}
			}

			Sleep(30);
		}

		void draw_round_timer()
		{
			if (game::Dvar_GetInt("cg_drawRoundTimer") == 0)
			{
				return;
			}

			const char* font_name = "fonts/bigDevFont";
			const float x = 5;
			const float y = 100;
			float scale = 1.0f;
			float color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
			game::Font_s* font = game::R_RegisterFont(font_name, 1);

			if (!font)
			{
				throw std::runtime_error("Font \"" + std::string(font_name) + "\" was invalid.");
			}

			std::string round_time = get_round_time();
			std::string round_ms = "." + get_round_ms();
			int time_width = game::GetStringWidth(round_time.c_str(), std::numeric_limits<int>::max(), font);

			// draw round time
			game::R_AddCmdDrawText(
				round_time.c_str(),
				std::numeric_limits<int>::max(),
				font,
				x,
				y * scale,
				scale,
				scale,
				0.0,
				color,
				0
			);

			// draw milliseconds
			game::R_AddCmdDrawText(
				round_ms.c_str(),
				std::numeric_limits<int>::max(),
				font,
				x + time_width,
				(y - 1) * scale,
				0.85f,
				0.85f,
				0.0,
				color,
				0
			);
		}
	}

	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			scheduler::loop(draw_round_timer, scheduler::renderer);
			scheduler::loop(update_round_timer, scheduler::async);
		}
	};
}

REGISTER_COMPONENT(round_timer::component)