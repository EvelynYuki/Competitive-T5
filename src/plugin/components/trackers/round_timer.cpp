#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/rendering/renderer.hpp>
#include <components/monitors/sound_monitor.hpp>
#include <components/monitors/round_monitor.hpp>
#include <components/config/dvars.hpp>
#include <plugin.hpp>

#include <utils/string.hpp>
#include <atomic>
#include <thread>

// round timer
namespace round_timer
{
	std::atomic round_id = 0;
	std::atomic generation = 0;

	namespace
	{
		std::chrono::steady_clock::time_point round_start_time;
		std::chrono::steady_clock::time_point last_pause_time;
		std::chrono::milliseconds total_paused_duration{ 0 };
		std::atomic paused = true;
		std::atomic force_paused = false;

		void reset_round_timer()
		{
			round_start_time = {};
			last_pause_time = {};
			total_paused_duration = std::chrono::milliseconds(0);
			paused = true;
			force_paused = false;
		}

		void round_end()
		{
			if (!dvars::cg_pauseRoundTimer->current.enabled)
			{
				return;
			}

			force_paused = true;
			last_pause_time = std::chrono::steady_clock::now();
		}

		void round_start(const int this_round, int start_delay_ms)
		{
			if (round_id.load() != this_round)
			{
				return;
			}

			const int local_generation = generation.load();

			reset_round_timer();

			if (round_monitor::round_number == 1)
			{
				start_delay_ms = 7300;
			}

			int elapsed = 0;
			auto last = std::chrono::steady_clock::now();

			while (elapsed < start_delay_ms)
			{
				if (generation.load() != local_generation)
				{
					return;
				}

				const bool game_paused = *game::GamePaused == 4;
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
			force_paused = false;
		}

		void round_start_normal(const int this_round)
		{
			round_start(this_round, 2500);
		}

		void round_start_dog_or_doc(const int this_round)
		{
			round_start(this_round, 0);
		}

		void round_start_monks(const int this_round)
		{
			round_start(this_round, 1500);
		}

		std::chrono::milliseconds get_elapsed_round_time()
		{
			if (round_start_time.time_since_epoch().count() == 0)
			{
				return std::chrono::milliseconds(0);
			}

			const auto now = std::chrono::steady_clock::now();
			std::chrono::milliseconds current_pause_offset{ 0 };

			const bool game_paused = *game::GamePaused == 4;
			if ((paused || game_paused) && last_pause_time.time_since_epoch().count() != 0)
			{
				current_pause_offset = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_pause_time);
			}

			return std::chrono::duration_cast<std::chrono::milliseconds>(now - round_start_time)
				- total_paused_duration
				- current_pause_offset;
		}

		std::string get_round_time(std::chrono::milliseconds elapsed)
		{
			const int64_t milliseconds = elapsed.count();
			const int hours = static_cast<int>(milliseconds / (1000 * 60 * 60));
			const int minutes = static_cast<int>(milliseconds % (1000 * 60 * 60) / (1000 * 60));
			const int seconds_val = static_cast<int>(milliseconds % (1000 * 60) / 1000);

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

		std::string get_round_ms(std::chrono::milliseconds elapsed)
		{
			const int milliseconds = static_cast<int>(elapsed.count() % 1000);

			// snap it to 5 steps a second
			int snapped = 0;
			if (milliseconds >= 100)
			{
				snapped = (milliseconds - 100) / 50 * 50 + 100;
				if (snapped >= 1000)
				{
					snapped = 950;
				}
			}

			const int display_cs = snapped / 10;
			char buffer[8];
			sprintf_s(buffer, "%02d", display_cs);

			return std::string(buffer);
		}

		void draw_round_timer()
		{
			const game::dvar_s* draw = dvars::cg_drawRoundTimer;
			if (draw && !draw->current.enabled)
			{
				return;
			}

			const auto* dvar_x = dvars::cg_roundTimerX;
			const auto* dvar_y = dvars::cg_roundTimerY;
			const auto* dvar_scale = dvars::cg_roundTimerScale;

			if (!dvar_x || !dvar_y || !dvar_scale)
			{
				return;
			}

			// get the position
			const auto x = dvar_x->current.value;
			const auto y = dvar_y->current.value;

			// get the scale
			const auto scale_value = dvar_scale->current.value;
			const auto scale = scale_value;
			const auto ms_scale = 0.85f * scale_value;

			// get the color
			const auto r = dvars::cg_roundTimerColorR->current.value;
			const auto g = dvars::cg_roundTimerColorG->current.value;
			const auto b = dvars::cg_roundTimerColorB->current.value;
			const float color[4] = { r, g, b, 1.0f };

			// decide if we should draw a shadow
			const auto shadow = dvars::cg_roundTimerShadow->current.enabled;
			constexpr float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.5f };
			constexpr float shadow_offset = 2.0f;

			// attempt to get the font
			auto* font = game::get_optional_font(dvars::cg_roundTimerFont);
			if (!font)
			{
				return;
			}

			// format the time
			const auto elapsed = get_elapsed_round_time();
			const auto round_time = get_round_time(elapsed);
			const auto round_ms = "." + get_round_ms(elapsed);

			// calculate positions separately
			const auto time_width = static_cast<int>(
				game::R_TextWidth(
					round_time.c_str(), INT_MAX, font
				) * scale
			);

			auto ms_width = static_cast<int>(
				game::R_TextWidth(
					round_ms.c_str(), INT_MAX, font
				) * ms_scale
			);

			if (!dvars::cg_drawRoundTimerMS->current.enabled)
			{
				ms_width = 0;
			}

			const auto total_width = time_width + ms_width;
			const int anchor = dvars::cg_roundTimerAnchor->current.integer;
			auto draw_x = x;

			// factor in the anchor value
			switch (anchor)
			{
			case dvars::AnchorType::LEFT:
				break;

			case dvars::AnchorType::CENTER:
				draw_x = x - total_width / 2.0f;
				break;

			case dvars::AnchorType::RIGHT:
				draw_x = x - total_width;
				break;
			}

			// draw round time
			if (shadow)
			{
				game::R_AddCmdDrawText(
					round_time.c_str(),
					INT_MAX,
					font,
					draw_x + shadow_offset,
					y * scale + shadow_offset,
					scale,
					scale,
					0.0,
					shadow_color,
					0
				);
			}

			game::R_AddCmdDrawText(
				round_time.c_str(),
				INT_MAX,
				font,
				draw_x,
				y * scale,
				scale,
				scale,
				0.0,
				color,
				0
			);

			// draw ms
			if (!dvars::cg_drawRoundTimerMS->current.enabled)
			{
				return;
			}

			if (shadow)
			{
				game::R_AddCmdDrawText(
					round_ms.c_str(),
					INT_MAX,
					font,
					draw_x + time_width + shadow_offset,
					y * scale - 1 + shadow_offset,
					ms_scale,
					ms_scale,
					0.0,
					shadow_color,
					0
				);
			}

			game::R_AddCmdDrawText(
				round_ms.c_str(),
				INT_MAX,
				font,
				draw_x + time_width,
				y * scale - 1,
				ms_scale,
				ms_scale,
				0.0,
				color,
				0
			);
		}

		scheduler::evaluation update_round_timer()
		{
			const bool game_paused = *game::GamePaused == 4;
			const bool round_pause = force_paused;
			const bool should_pause = game_paused || round_pause;

			if (should_pause && !paused)
			{
				paused = true;
				last_pause_time = std::chrono::steady_clock::now();
			}
			else if (!should_pause && paused)
			{
				paused = false;
				if (last_pause_time.time_since_epoch().count() != 0)
				{
					total_paused_duration += std::chrono::duration_cast<std::chrono::milliseconds>(
						std::chrono::steady_clock::now() - last_pause_time);
					last_pause_time = {};
				}
			}

			return scheduler::reschedule;
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			// start timer loops
			renderer::add(draw_round_timer);

			// update every 25ms
			t5m::pluto()->scheduler()->every(
				update_round_timer,
				25,
				scheduler::thread::main
			);

			// round starts
			sound_monitor::add_listener("mus_zombie_round_start", [] {
				const int this_round = round_id.fetch_add(1) + 1;
				generation.fetch_add(1);

				std::thread([this_round] {
					round_start_normal(this_round);
				}).detach();
			});

			sound_monitor::add_listener("mus_zombie_dog_start", [] {
				const int this_round = round_id.fetch_add(1) + 1;
				generation.fetch_add(1);

				std::thread([this_round] {
					round_start_dog_or_doc(this_round);
				}).detach();
			});

			sound_monitor::add_listener("zmb_ape_intro_sonicboom_fnt", [] {
				if (*game::G_LevelID != COSMODROME_ID)
				{
					return;
				}

				const int this_round = round_id.fetch_add(1) + 1;
				generation.fetch_add(1);

				std::thread([this_round] {
					round_start_monks(this_round);
				}).detach();
			});

			// round end sounds
			sound_monitor::add_listener("mus_zombie_round_over", round_end);
			sound_monitor::add_listener("mus_zombie_dog_end", round_end);
			sound_monitor::add_listener("zmb_vox_pentann_thiefend_bad", round_end);
			sound_monitor::add_listener("zmb_vox_pentann_thiefend_good", round_end);
		}

		void on_map_init() override
		{
			generation.fetch_add(1);
			round_id.store(0);
			reset_round_timer();
		}

		void on_map_shutdown() override
		{
			generation.fetch_add(1);
			round_id.store(0);
			reset_round_timer();
		}
	};
}

REGISTER_COMPONENT(round_timer::component)