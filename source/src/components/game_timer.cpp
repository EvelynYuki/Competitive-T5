#include <std_include.hpp>

#ifndef CT5_LITE
#include "game_timer.hpp"
#include "renderer.hpp"
#include "threader.hpp"
#include "notify.hpp"

#include <utils/timer.hpp>

namespace game_timer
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
	bool initialized = false;
	bool started_from_lander = false;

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
			const int level_time = *game::G_LevelTime;
			const auto time = static_cast<int64_t>(level_time) * 500000LL;
			const auto total_ms = time / 10000;
			const auto elapsed = static_cast<std::chrono::milliseconds>(total_ms);
			level_timer.set_elapsed(elapsed);

			const auto& timer_to_use = get_timer();
			const auto game_time = timer_to_use.format(timer_to_use.elapsed(), draw_ms);
			const auto len = std::strlen(game_time.c_str());
			const auto non_ms_width = static_cast<float>(game::R_TextWidth(game_time.c_str(), len, font));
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

	void register_settings()
	{
		static game::dvar_s* pl_drawGt =
			game::Dvar_RegisterBool("pl_drawGt", false, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtMilliseconds =
			game::Dvar_RegisterBool("pl_gtMilliseconds", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtShadow =
			game::Dvar_RegisterBool("pl_gtShadow", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtTimingMethod =
			game::Dvar_RegisterString("pl_gtTimingMethod", "Level Time", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtFont =
			game::Dvar_RegisterString("pl_gtFont", "Large", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtAlignment =
			game::Dvar_RegisterString("pl_gtAlignment", "Left", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtScale =
			game::Dvar_RegisterFloat("pl_gtScale", 1.0f, 0.5f, 2.0f, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtColor =
			game::Dvar_RegisterColor("pl_gtColor", 1.0f, 1.0f, 1.0f, 1.0f, game::DVAR_ARCHIVE, "");

		const auto x = static_cast<float>(*game::WindowWidth);
		static game::dvar_s* pl_gtX =
			game::Dvar_RegisterFloat("pl_gtX", 10.0f, 0.0f, x, game::DVAR_ARCHIVE, "");

		const auto y = static_cast<float>(*game::WindowHeight);
		static game::dvar_s* pl_gtY =
			game::Dvar_RegisterFloat("pl_gtY", 60.0f, 0.0f, y, game::DVAR_ARCHIVE, "");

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
				{
					"Debug (Large)",
					"Debug (Small)",
					"Console",
					"Extra Large",
					"Large",
					"Bold",
					"Normal",
					"Small"
				},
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

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			renderer::add(draw_game_timer);
			threader::add(watch_for_pauses);

			notify::on("lander_grounded", []
			{
				const auto using_control = !std::strcmp(timing_method->get(), "Player Control");
				const auto on_ascension = game::get_map_name() == "zombie_cosmodrome";
				if (on_ascension && using_control && !started_from_lander)
				{
					started_from_lander = true;
					control_timer.reset();
					control_timer.start();
				}
			});

			notify::on("fade_in_complete", []
			{
				const auto using_control = !std::strcmp(timing_method->get(), "Player Control");
				const auto on_ascension = game::get_map_name() == "zombie_cosmodrome";

				// don't start on ascension from this notify, we'll go off the lander
				if (using_control && !on_ascension)
				{
					control_timer.reset();
					control_timer.start();
				}
			});
		}

		void on_game_init() override
		{
			started_from_lander = false;

			control_timer.stop();
			control_timer.reset();
		}

		void on_game_shutdown() override
		{
			started_from_lander = false;

			control_timer.stop();
			control_timer.reset();
		}
	};
}

REGISTER_COMPONENT(game_timer::component)
#endif
