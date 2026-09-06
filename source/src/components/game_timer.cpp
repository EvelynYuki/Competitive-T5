#include <std_include.hpp>

#include "game_timer.hpp"
#include "callbacks.hpp"
#include "rounds.hpp"

#include <utils/timer.hpp>

namespace components::game_timer
{
	static settings::Toggle* draw_timer;
	static settings::Toggle* draw_millis;
	static settings::Toggle* draw_shadow;
	static settings::Choice* timing_method;
	static settings::Choice* timer_font;
	static settings::Choice* timer_alignment;
	static settings::PreciseSlider* timer_scale;
	static settings::PreciseSlider* timer_x;
	static settings::PreciseSlider* timer_y;
	static settings::Color* timer_color;

	static utils::timer::Timer level_timer;
	static utils::timer::Timer control_timer;
	static std::vector<round_time_t> times{};
	bool started_from_lander = false;
	bool initialized = false;

	static std::unordered_set<int> rounds_being_tracked =
	{
		5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 67, 70, 75, 80, 85,
		90, 95, 100, 110, 120, 130, 140, 150, 160, 163, 170, 180, 190, 200,
		210, 220, 230, 240, 250, 255
	};

	namespace
	{
		utils::timer::Timer& get_timer()
		{
			const auto method = timing_method->get();
			if (std::strcmp(method, "Level Time") == 0)
			{
				return level_timer;
			}

			return control_timer;
		}

		void apply_alignment(float total_width, float& x)
		{
			const auto alignment = timer_alignment->get();

			if (std::strcmp(alignment, "Center") == 0)
			{
				x -= total_width * 0.5f;
			}
			else if (std::strcmp(alignment, "Right") == 0)
			{
				x -= total_width;
			}
		}

		void watch_for_pauses()
		{
			auto coop = game::is_coop();
			auto game_paused = game::is_paused();

			// don't pause timer in coop
			if (!coop)
			{
				if (game_paused)
				{
					control_timer.pause();
				}
				else
				{
					control_timer.resume();
				}
			}
		}

		void draw_game_timer()
		{
			if (!initialized)
			{
				return;
			}

			// don't draw for non-host players
			if (game::is_non_host())
			{
				return;
			}

			const auto draw = draw_timer->get();
			if (!draw)
			{
				return;
			}

			// get the position
			auto x = timer_x->get();
			const auto y = timer_y->get();
			const auto draw_ms = draw_millis->get();

			// get the scale
			const auto scale = timer_scale->get();

			// get the color
			const auto c = timer_color->get();
			const float color[4] = { c.r, c.g, c.b, c.a };

			// decide if we should draw a shadow
			const auto shadow = draw_shadow->get();

			// attempt to get the font
			auto* font = settings::get_font(timer_font->get());
			if (!font)
			{
				return;
			}

			// set the level timer time
			const int level_time = *game::vars::eventTime;
			const auto time = static_cast<int64_t>(level_time) * 500000LL;
			const auto total_ms = time / 10000;
			const auto elapsed = static_cast<std::chrono::milliseconds>(total_ms);
			level_timer.set_elapsed(elapsed);

			// also tick the control timer
			control_timer.elapsed();

			const auto& timer_to_use = get_timer();
			const auto game_time = timer_to_use.format(timer_to_use.elapsed(), draw_ms);
			const auto len = std::strlen(game_time.c_str());
			const auto non_ms_width = static_cast<float>(game::funcs::R_TextWidth(game_time.c_str(), len, font));
			const auto total_width = non_ms_width * scale;

			// factor in the anchor value
			apply_alignment(total_width, x);

			// draw game time
			game::rendering::text(
				game_time.c_str(),
				font,
				x,
				y * scale,
				scale,
				color,
				shadow
			);
		}
	}

	std::vector<round_time_t>& get_times()
	{
		return times;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			callbacks::on_render(draw_game_timer);
			callbacks::on_frame(watch_for_pauses);

			callbacks::on_gsc_notify("lander_grounded", []
			{
				const auto on_ascension = game::get_map_name() == "zombie_cosmodrome";
				if (on_ascension && !started_from_lander)
				{
					started_from_lander = true;
					control_timer.start();
				}
			});

			callbacks::on_gsc_notify("fade_in_complete", []
			{
				const auto on_ascension = game::get_map_name() == "zombie_cosmodrome";

				// don't start on ascension from this notify, we'll go off the lander
				if (!on_ascension)
				{
					control_timer.start();
				}
			});
		}

		void on_game_init() override
		{
			started_from_lander = false;
			times.clear();

			control_timer.stop();
			control_timer.reset();
		}

		void on_game_shutdown() override
		{
			started_from_lander = false;
			times.clear();

			control_timer.stop();
			control_timer.reset();
		}

		void on_round_switch() override
		{
			const auto& timer = get_timer();
			const auto round = rounds::round_number;
			const auto time = std::chrono::duration_cast<std::chrono::milliseconds>(timer.accumulated_);
			const auto data = round_time_t{ round, time };

			if (rounds_being_tracked.contains(round))
			{
				times.emplace_back(data);
			}
		}

		void register_settings() override
		{
			game::funcs::Dvar_RegisterBool("pl_drawGt", false, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_gtMilliseconds", true, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_gtShadow", true, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_gtTimingMethod", "Level Time", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_gtFont", "Large", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_gtAlignment", "Left", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_gtScale", 1.0f, 0.5f, 2.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterColor("pl_gtColor", 1.0f, 1.0f, 1.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_gtX", 10.0f, 0.0f,
				static_cast<float>(game::vars::vidConfig->displayWidth), game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_gtY", 60.0f, 0.0f,
				static_cast<float>(game::vars::vidConfig->displayHeight), game::structs::DVAR_ARCHIVE, "");

			// category
			static auto* game_timer = new settings::Category("Game Timer");
			settings::register_category(game_timer);

			// disclaimer
			{
				static auto* info = new settings::Text(
					"Disclaimer: This will not work for offhost players."
					"\nOn coop games, you may have to fast restart in order for it to be accurate.",
					{
						1.0f,
						200.0f / 255.0f,
						55.0f / 255.0f,
						0.85f
					}
				);
				settings::register_setting(info, game_timer);
			}

			// toggle
			{
				draw_timer = new settings::Toggle("Enabled", "", "pl_drawGt");
				settings::register_setting(draw_timer, game_timer);
			}

			// milliseconds
			{
				draw_millis = new settings::Toggle("Milliseconds", "", "pl_gtMilliseconds");
				settings::register_setting(draw_millis, game_timer);
			}

			// shadow
			{
				draw_shadow = new settings::Toggle("Text Shadow", "", "pl_gtShadow");
				settings::register_setting(draw_shadow, game_timer);
			}

			// timing method
			{
				timing_method = new settings::Choice(
					"Timing Method", "",
					{
						"Level Time",
						"Player Control"
					},
					"pl_gtTimingMethod"
				);
				settings::register_setting(timing_method, game_timer);
			}

			// font
			{
				timer_font = new settings::Choice(
					"Font", "",
					{ "Debug (Large)", "Debug (Small)", "Console",
						"Extra Large", "Large", "Bold", "Normal", "Small" },
					"pl_gtFont"
				);
				settings::register_setting(timer_font, game_timer);
			}

			// anchor
			{
				timer_alignment = new settings::Choice(
					"Alignment", "",
					{
						"Left",
						"Center",
						"Right"
					},
					"pl_gtAlignment"
				);
				settings::register_setting(timer_alignment, game_timer);
			}

			// scale
			{
				timer_scale = new settings::PreciseSlider("Scale", "", "pl_gtScale", 0.1f, 0.5f);
				settings::register_setting(timer_scale, game_timer);
			}

			// x
			{
				timer_x = new settings::PreciseSlider("X Position", "", "pl_gtX");
				settings::register_setting(timer_x, game_timer);
			}

			// y
			{
				timer_y = new settings::PreciseSlider("Y Position", "", "pl_gtY");
				settings::register_setting(timer_y, game_timer);
			}

			// color
			{
				timer_color = new settings::Color("Color", "", "pl_gtColor");
				settings::register_setting(timer_color, game_timer);
			}

			initialized = true;
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::game_timer;
		}
	};
}

REGISTER_COMPONENT(components::game_timer::component)
