#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "sound_monitor.hpp"
#include "components/scheduler.hpp"
#include "round_monitor.hpp"

#include <utils/string.hpp>
#include <atomic>
#include <thread>

// round timer
namespace round_timer
{
	bool paused = false;
	bool restarted = false;
	std::atomic<int> round_id = 0;
	std::atomic<int> generation = 0;

	namespace
	{
		int seconds = 0;
		std::chrono::steady_clock::time_point last_update = std::chrono::steady_clock::now();

		void sleep_while_unpaused(int sleep_time, int local_generation)
		{
			int elapsed = 0;
			auto last = std::chrono::steady_clock::now();

			while (elapsed < sleep_time)
			{
				// check if the start of the buffer meets the conditions
				// cancel if this thread is outdated (generation changed)
				if (generation.load() != local_generation)
				{
					return;
				}

				bool game_paused = *game::GamePaused == 4;
				if (!game_paused)
				{
					auto now = std::chrono::steady_clock::now();
					auto delta = std::chrono::duration_cast<std::chrono::milliseconds>(now - last).count();

					elapsed += static_cast<int>(delta);
					last = now;
				}
				else
				{
					// reset timer to avoid counting paused time
					last = std::chrono::steady_clock::now();
				}

				Sleep(5);
			}
		}

		void reset_round_timer()
		{
			seconds = 0;
			paused = true;
			last_update = std::chrono::steady_clock::now();
		}

		void round_end()
		{
			paused = true;
		}

		void round_start(int this_round, int start_delay, bool special_round)
		{
			// dont start if this round doesnt match
			if (round_id.load() != this_round)
			{
				return;
			}

			// store generation for this thread instance
			int local_generation = generation.load();

			// reset timer just in case
			reset_round_timer();

			if (round_monitor::round_number == 1)
			{
				// they start spawning wayyy later on round 1
				sleep_while_unpaused(8075, local_generation);
			}
			else
			{
				// round start sounds are a bit early
				sleep_while_unpaused(start_delay, local_generation);
			}

			// before unpausing check if thread is still valid
			if (generation.load() != local_generation)
			{
				return;
			}

			paused = false;
		}

		void round_start_dog_or_doc(int this_round)
		{
			round_start(this_round, 0, true);
		}

		void round_start_monks(int this_round)
		{
			round_start(this_round, 1500, true);
		}

		void round_start_normal(int this_round)
		{
			round_start(this_round, 3100, false);
		}

		std::string get_round_time()
		{
			int secs = seconds;

			if (secs == 0)
			{
				return "0";
			}

			auto round_time = static_cast<int64_t>(secs) * 500000LL;
			auto ms_val = round_time / 10000;

			int hours = static_cast<int>(ms_val / (1000 * 60 * 60));
			int minutes = static_cast<int>((ms_val % (1000 * 60 * 60)) / (1000 * 60));
			int seconds_val = static_cast<int>((ms_val % (1000 * 60)) / 1000);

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
			int secs = seconds;

			if (secs == 0)
			{
				return "00";
			}

			auto round_time = static_cast<int64_t>(secs) * 500000LL;
			auto ms_val = round_time / 10000;
			int milliseconds = static_cast<int>((ms_val % 1000) / 10);

			char buffer[8];
			sprintf_s(buffer, "%02d", milliseconds);
			return std::string(buffer);
		}

		void update_round_timer()
		{
			const char* mapname = game::GetDvarString("mapname");
			bool is_frontend = utils::string::compare(mapname, "frontend");
			bool is_moon = utils::string::compare(mapname, "zombie_moon");
			bool is_doa = utils::string::compare(mapname, "zombietron");

			if (is_frontend || is_moon || is_doa)
			{
				reset_round_timer();
				return;
			}

			// reset timer on level restart
			if (restarted)
			{
				reset_round_timer();
				restarted = false;
				return;
			}

			// increment seconds when not paused
			bool game_paused = *game::GamePaused == 4;
			bool pause_timer = game_paused || paused;
			auto now = std::chrono::steady_clock::now();

			if (pause_timer)
			{
				last_update = now;
			}
			else
			{
				auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_update).count();

				if (elapsed_ms >= 50)
				{
					int ticks = static_cast<int>(elapsed_ms / 50);
					seconds += ticks;
					last_update += std::chrono::milliseconds(ticks * 50);
				}
			}

			Sleep(5);
		}

		void draw_round_timer()
		{
			if (game::GetDvarInt("cg_drawRoundTimer") == 0)
			{
				return;
			}

			game::dvar_s* dvar_x = game::GetDvar("cg_roundTimerX");
			game::dvar_s* dvar_y = game::GetDvar("cg_roundTimerY");
			game::dvar_s* dvar_scale = game::GetDvar("cg_roundTimerScale");

			if (!dvar_x || !dvar_y || !dvar_scale)
			{
				return;
			}

			// get the position
			float scale_value = dvar_scale->current.value;
			float base_x = dvar_x->current.integer;
			float base_y = dvar_y->current.integer;
			float scale = scale_value;
			float ms_scale = 0.85f * scale_value;

			// get the color
			float r = game::GetDvarFloat("cg_roundTimerColorR");
			float g = game::GetDvarFloat("cg_roundTimerColorG");
			float b = game::GetDvarFloat("cg_roundTimerColorB");
			float color[4] = { r, g, b, 1.0f };

			// get if we should draw a shadow
			bool shadow = game::GetDvarInt("cg_roundTimerShadow") == 1;
			float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.5f };
			float shadow_offset = 2.0f;

			// attempt to get the font
			game::Font_s* font = game::get_optional_font("cg_roundTimerFont");
			if (!font)
			{
				return;
			}

			// format the time
			std::string round_time = get_round_time();
			std::string round_ms = "." + get_round_ms();

			// calculate the positions since we will render the milliseconds separately
			int time_width = static_cast<int>(game::R_TextWidth(round_time.c_str(),
				std::numeric_limits<int>::max(), font) * scale);
			int ms_width = static_cast<int>(game::R_TextWidth(round_ms.c_str(),
				std::numeric_limits<int>::max(), font) * ms_scale);
			float total_width = time_width + ms_width;

			// adjust the position based on the anchor
			const char* anchor = game::GetDvarString("cg_roundTimerAnchor");
			float draw_x = base_x;
			if (utils::string::compare(anchor, "Right"))
			{
				draw_x = base_x - (time_width + ms_width);
			}
			else if (utils::string::compare(anchor, "Center"))
			{
				draw_x = base_x - (total_width / 2.0f);
			}

			// finally draw the round timer
			if (shadow)
			{
				game::R_AddCmdDrawText(
					round_time.c_str(),
					std::numeric_limits<int>::max(),
					font,
					draw_x + shadow_offset,
					(base_y * scale) + shadow_offset,
					scale,
					scale,
					0.0,
					shadow_color,
					0
				);
			}

			game::R_AddCmdDrawText(
				round_time.c_str(),
				std::numeric_limits<int>::max(),
				font,
				draw_x,
				base_y * scale,
				scale,
				scale,
				0.0,
				color,
				0
			);

			// milliseconds, slightly smaller
			float ms_draw_x = draw_x + time_width;
			if (shadow)
			{
				game::R_AddCmdDrawText(
					round_ms.c_str(),
					std::numeric_limits<int>::max(),
					font,
					ms_draw_x + shadow_offset,
					(base_y * scale) - 1 + shadow_offset,
					ms_scale,
					ms_scale,
					0.0,
					shadow_color,
					0
				);
			}

			game::R_AddCmdDrawText(
				round_ms.c_str(),
				std::numeric_limits<int>::max(),
				font,
				ms_draw_x,
				(base_y * scale) - 1,
				ms_scale,
				ms_scale,
				0.0,
				color,
				0
			);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			scheduler::loop(draw_round_timer, scheduler::renderer);
			scheduler::loop(update_round_timer, scheduler::async);

			// normal round start
			sound_monitor::add_listener("mus_zombie_round_start", []() {
				// increment round id first
				const int this_round = round_id.fetch_add(1) + 1;

				// increment generation to cancel old threads
				generation.fetch_add(1);

				std::thread([this_round]() {
					round_start_normal(this_round);
					}).detach();
			});

			// dog and doc round start
			sound_monitor::add_listener("mus_zombie_dog_start", []() {
				const int this_round = round_id.fetch_add(1) + 1;
				generation.fetch_add(1);

				std::thread([this_round]() {
					round_start_dog_or_doc(this_round);
					}).detach();
			});

			// monkey round start
			sound_monitor::add_listener("zmb_ape_intro_sonicboom_fnt", []() {
				if (*game::G_LevelId != 189)
				{
					return;
				}
				const int this_round = round_id.fetch_add(1) + 1;
				generation.fetch_add(1);

				std::thread([this_round]() {
					round_start_monks(this_round);
					}).detach();
			});

			// normal round end
			sound_monitor::add_listener("mus_zombie_round_over", []() {
				round_end();
			});

			// monkey and dog round end
			sound_monitor::add_listener("mus_zombie_dog_end", []() {
				round_end();
			});

			// five doc bad round end
			sound_monitor::add_listener("zmb_vox_pentann_thiefend_bad", []() {
				round_end();
			});

			// five doc good round end
			sound_monitor::add_listener("zmb_vox_pentann_thiefend_good", []() {
				round_end();
			});
		}

		void level_restart() override
		{
			restarted = true;

			// cancel old threads by bumping generation
			generation.fetch_add(1);

			// reset round id so new rounds start fresh
			round_id.store(0);
		}
	};
}

REGISTER_COMPONENT(round_timer::component)