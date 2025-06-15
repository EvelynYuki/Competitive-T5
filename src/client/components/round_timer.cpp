#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "sound_monitor.hpp"
#include "components/scheduler.hpp"
#include "game_monitor.hpp"

#include <utils/string.hpp>
#include <atomic>
#include <thread>

// round timer
namespace round_timer
{
	std::atomic<int> round_id = 0;
	std::atomic<int> generation = 0;

	namespace
	{
		std::chrono::steady_clock::time_point round_start_time;
		std::chrono::steady_clock::time_point last_pause_time;
		std::chrono::milliseconds total_paused_duration{ 0 };
		std::atomic<bool> paused = true;

		void reset_round_timer()
		{
			round_start_time = {};
			last_pause_time = {};
			total_paused_duration = std::chrono::milliseconds(0);
			paused = true;
		}

		void round_end()
		{
			paused = true;
			last_pause_time = std::chrono::steady_clock::now();
		}

		void round_start(int this_round, int start_delay_ms)
		{
			if (round_id.load() != this_round)
			{
				return;
			}

			int local_generation = generation.load();

			reset_round_timer();

			if (game_monitor::round_number == 1)
			{
				start_delay_ms = 8075;
			}

			int elapsed = 0;
			auto last = std::chrono::steady_clock::now();

			while (elapsed < start_delay_ms)
			{
				if (generation.load() != local_generation)
				{
					return;
				}

				bool game_paused = *game::GamePaused == 4;
				if (!game_paused)
				{
					auto now = std::chrono::steady_clock::now();
					elapsed += static_cast<int>(
						std::chrono::duration_cast<std::chrono::milliseconds>(now - last).count()
					);
					last = now;
				}
				else
				{
					last = std::chrono::steady_clock::now();
				}

				Sleep(5);
			}

			if (generation.load() != local_generation)
			{
				return;
			}

			round_start_time = std::chrono::steady_clock::now();
			last_pause_time = {};
			total_paused_duration = std::chrono::milliseconds(0);
			paused = false;
		}

		void round_start_normal(int this_round)
		{
			round_start(this_round, 3100);
		}

		void round_start_dog_or_doc(int this_round)
		{
			round_start(this_round, 0);
		}

		void round_start_monks(int this_round)
		{
			round_start(this_round, 1500);
		}

		std::chrono::milliseconds get_elapsed_round_time()
		{
			if (round_start_time.time_since_epoch().count() == 0)
			{
				return std::chrono::milliseconds(0);
			}

			auto now = std::chrono::steady_clock::now();
			std::chrono::milliseconds current_pause_offset{ 0 };

			bool game_paused = *game::GamePaused == 4;
			if ((paused || game_paused) && last_pause_time.time_since_epoch().count() != 0)
			{
				current_pause_offset = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_pause_time);
			}

			return std::chrono::duration_cast<std::chrono::milliseconds>(now - round_start_time)
				- total_paused_duration
				- current_pause_offset;
		}

		std::string get_round_time()
		{
			int64_t milliseconds = get_elapsed_round_time().count();

			int hours = static_cast<int>(milliseconds / (1000 * 60 * 60));
			int minutes = static_cast<int>((milliseconds % (1000 * 60 * 60)) / (1000 * 60));
			int seconds_val = static_cast<int>((milliseconds % (1000 * 60)) / 1000);

			char buffer[16];
			if (hours > 0)
			{
				sprintf_s(buffer, "%d:%02d:%02d", hours, minutes, seconds_val);
			}
			else if (minutes > 0)
			{
				sprintf_s(buffer, "%d:%02d", minutes, seconds_val);
			}
			else
			{
				sprintf_s(buffer, "%d", seconds_val);
			}

			return std::string(buffer);
		}

		std::string get_round_ms()
		{
			int milliseconds = static_cast<int>(get_elapsed_round_time().count() % 1000);

			// snap it to 5 steps a second
			int snapped = 0;
			if (milliseconds >= 100)
			{
				snapped = ((milliseconds - 100) / 50) * 50 + 100;
				if (snapped >= 1000)
				{
					snapped = 950;
				}
			}

			int display_cs = snapped / 10;
			char buffer[8];
			sprintf_s(buffer, "%02d", display_cs);

			return std::string(buffer);
		}

		void draw_round_timer()
		{
			// handle pause state
			bool game_paused = *game::GamePaused == 4;

			if (game_paused && !paused)
			{
				paused = true;
				last_pause_time = std::chrono::steady_clock::now();
			}
			else if (!game_paused && paused)
			{
				paused = false;
				if (last_pause_time.time_since_epoch().count() != 0)
				{
					total_paused_duration += std::chrono::duration_cast<std::chrono::milliseconds>(
						std::chrono::steady_clock::now() - last_pause_time);
					last_pause_time = {};
				}
			}

			if (game::GetDvarInt("cg_drawRoundTimer") == 0)
			{
				return;
			}

			auto* dvar_x = game::GetDvar("cg_roundTimerX");
			auto* dvar_y = game::GetDvar("cg_roundTimerY");
			auto* dvar_scale = game::GetDvar("cg_roundTimerScale");

			if (!dvar_x || !dvar_y || !dvar_scale)
			{
				return;
			}

			// get the position
			float scale = dvar_scale->current.value;
			float x = dvar_x->current.integer;
			float y = dvar_y->current.integer;
			float ms_scale = 0.85f * scale;

			// get the color
			float r = game::GetDvarFloat("cg_roundTimerColorR");
			float g = game::GetDvarFloat("cg_roundTimerColorG");
			float b = game::GetDvarFloat("cg_roundTimerColorB");
			float color[4] = { r, g, b, 1.0f };

			// decide if we should draw a shadow
			bool shadow = game::GetDvarInt("cg_roundTimerShadow") == 1;
			float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.5f };
			float shadow_offset = 2.0f;

			// attempt to get the font
			auto* font = game::get_optional_font("cg_roundTimerFont");
			if (!font)
			{
				return;
			}

			// format the time
			std::string round_time = get_round_time();
			std::string round_ms = "." + get_round_ms();

			// calculate the positions since we will render the milliseconds separately
			int time_width = static_cast<int>(game::R_TextWidth(round_time.c_str(), INT_MAX, font) * scale);
			int ms_width = static_cast<int>(game::R_TextWidth(round_ms.c_str(), INT_MAX, font) * ms_scale);

			if (game::GetDvarInt("cg_roundTimerMs") == 0)
			{
				ms_width = 0;
			}

			float total_width = time_width + ms_width;
			const char* anchor = game::GetDvarString("cg_roundTimerAnchor");
			float draw_x = x;

			// factor in the anchor value
			if (utils::string::compare(anchor, "Right"))
			{
				draw_x = x - total_width;
			}
			else if (utils::string::compare(anchor, "Center"))
			{
				draw_x = x - (total_width / 2.0f);
			}

			// draw round time
			if (shadow)
			{
				game::R_AddCmdDrawText(round_time.c_str(), INT_MAX, font,
					draw_x + shadow_offset, (y * scale) + shadow_offset,
					scale, scale, 0.0, shadow_color, 0);
			}

			game::R_AddCmdDrawText(round_time.c_str(), INT_MAX, font,
				draw_x, y * scale,
				scale, scale, 0.0, color, 0);

			// draw ms
			if (game::GetDvarInt("cg_roundTimerMs") == 0)
			{
				return;
			}

			if (shadow)
			{
				game::R_AddCmdDrawText(round_ms.c_str(), INT_MAX, font,
					draw_x + time_width + shadow_offset, (y * scale) - 1 + shadow_offset,
					ms_scale, ms_scale, 0.0, shadow_color, 0);
			}

			game::R_AddCmdDrawText(round_ms.c_str(), INT_MAX, font,
				draw_x + time_width, (y * scale) - 1,
				ms_scale, ms_scale, 0.0, color, 0);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// draw the timer
			scheduler::loop(draw_round_timer, scheduler::renderer);

			// round starts
			sound_monitor::add_listener("mus_zombie_round_start", []() {
				const int this_round = round_id.fetch_add(1) + 1;
				generation.fetch_add(1);

				std::thread([this_round]() {
					round_start_normal(this_round);
				}).detach();
			});

			sound_monitor::add_listener("mus_zombie_dog_start", []() {
				const int this_round = round_id.fetch_add(1) + 1;
				generation.fetch_add(1);

				std::thread([this_round]() {
					round_start_dog_or_doc(this_round);
				}).detach();
			});

			sound_monitor::add_listener("zmb_ape_intro_sonicboom_fnt", []() {
				if (*game::G_LevelID != COSMODROME_ID)
				{
					return;
				}

				const int this_round = round_id.fetch_add(1) + 1;
				generation.fetch_add(1);

				std::thread([this_round]() {
					round_start_monks(this_round);
				}).detach();
			});

			// round end sounds
			sound_monitor::add_listener("mus_zombie_round_over", round_end);
			sound_monitor::add_listener("mus_zombie_dog_end", round_end);
			sound_monitor::add_listener("zmb_vox_pentann_thiefend_bad", round_end);
			sound_monitor::add_listener("zmb_vox_pentann_thiefend_good", round_end);
		}

		void level_restart() override
		{
			generation.fetch_add(1);
			round_id.store(0);
			reset_round_timer();
		}
	};
}

REGISTER_COMPONENT(round_timer::component)