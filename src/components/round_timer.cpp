#include <std_include.hpp>

#ifndef CT5_LITE

#include "round_timer.hpp"

#include "renderer.hpp"
#include "threader.hpp"
#include "settings/settings.hpp"

#include <utils/timer.hpp>

namespace round_timer
{
	bool initalized = false;
	int restart_id = 0;
	int last_restart_id = 0;

	static settings::Toggle* draw_timer;
	static settings::Toggle* draw_millis;
	static settings::Toggle* draw_shadow;
	static settings::Choice* timer_font;
	static settings::Choice* timer_alignment;
	static settings::PreciseSlider* timer_scale;
	static settings::PreciseSlider* timer_x;
	static settings::PreciseSlider* timer_y;
	static settings::Color* timer_color;

	static utils::timer::Timer timer;

	namespace
	{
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
					timer.pause();
				}
				else
				{
					timer.resume();
				}
			}
		}

		void draw_round_timer()
		{
			if (!initalized)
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

			// format the time
			const auto round_time = timer.format(timer.elapsed(), draw_ms);

			// calculate the width
			const auto len = std::strlen(round_time.c_str());
			const auto text_width = static_cast<float>(game::R_TextWidth(round_time.c_str(), len, font));
			const auto final_width = text_width * scale;

			// factor in the anchor value
			apply_alignment(final_width, x);

			// draw game time
			game::rendering::text(
				round_time.c_str(),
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
		static game::dvar_s* pl_drawRt =
			game::Dvar_RegisterBool("pl_drawRt", false, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_rtMilliseconds =
			game::Dvar_RegisterBool("pl_rtMilliseconds", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_rtShadow =
			game::Dvar_RegisterBool("pl_rtShadow", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_rtFont =
			game::Dvar_RegisterString("pl_rtFont", "Large", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_rtAlignment =
			game::Dvar_RegisterString("pl_rtAlignment", "Left", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_rtScale =
			game::Dvar_RegisterFloat("pl_rtScale", 1.0f, 0.5f, 2.0f, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_rtColor =
			game::Dvar_RegisterColor("pl_rtColor", 1.0f, 1.0f, 1.0f, 1.0f, game::DVAR_ARCHIVE, "");

		const auto x = static_cast<float>(*game::WindowWidth);
		static game::dvar_s* pl_rtX =
			game::Dvar_RegisterFloat("pl_rtX", 12.0f, 0.0f, x, game::DVAR_ARCHIVE, "");

		const auto y = static_cast<float>(*game::WindowHeight);
		static game::dvar_s* pl_rtY =
			game::Dvar_RegisterFloat("pl_rtY", 120.0f, 0.0f, y, game::DVAR_ARCHIVE, "");

		// category
		static auto* category = new settings::Category("Round Timer");
		settings::register_category(category);

		// toggle
		{
			draw_timer = new settings::Toggle("Enabled", "", "pl_drawRt");
			settings::register_setting(draw_timer, category);
		}

		// milliseconds
		{
			draw_millis = new settings::Toggle("Milliseconds", "", "pl_rtMilliseconds");
			settings::register_setting(draw_millis, category);
		}

		// shadow
		{
			draw_shadow = new settings::Toggle("Text Shadow", "", "pl_rtShadow");
			settings::register_setting(draw_shadow, category);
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

				"pl_rtFont"
			);
			settings::register_setting(timer_font, category);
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

				"pl_rtAlignment"
			);
			settings::register_setting(timer_alignment, category);
		}

		// scale
		{
			timer_scale = new settings::PreciseSlider("Scale", "", "pl_rtScale", 0.1f, 0.5f);
			settings::register_setting(timer_scale, category);
		}

		// x
		{
			timer_x = new settings::PreciseSlider("X Position", "", "pl_rtX");
			settings::register_setting(timer_x, category);
		}

		// y
		{
			timer_y = new settings::PreciseSlider("Y Position", "", "pl_rtY");
			settings::register_setting(timer_y, category);
		}

		// color
		{
			timer_color = new settings::Color("Color", "", "pl_rtColor");
			settings::register_setting(timer_color, category);
		}

		initalized = true;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			renderer::add(draw_round_timer);
			threader::add(watch_for_pauses);
		}

		void on_game_init() override
		{
			++restart_id;
			timer.reset();
			timer.stop();
		}

		void on_game_shutdown() override
		{
			timer.reset();
			timer.stop();
		}

		void on_round_start() override
		{
			if (restart_id > 0 && restart_id != last_restart_id)
			{
				last_restart_id = restart_id;
				return;
			}

			timer.reset();
			timer.start();
		}

		void on_round_end() override
		{
			timer.stop();
		}
	};
}

REGISTER_COMPONENT(round_timer::component)

#endif
