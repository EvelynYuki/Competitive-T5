#include <std_include.hpp>

#ifndef CT5_LITE

#include "pap_timer.hpp"

#include "renderer.hpp"
#include "threader.hpp"
#include "sound_monitor.hpp"

#include <utils/timer.hpp>

namespace pap_timer
{
	bool initalized = false;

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
		void start_timer()
		{
			// reset it
			timer.stop();
			timer.reset();

			// 2 mins = time its on the map
			// 15s = time the lighthouse is freaking out to find a spot
			// 5700ms = time for the pap to rise out of the water
			const auto time = 2min + 15s + 5700ms;
			timer.set_countdown(true);
			timer.set_remaining(time);
			timer.start();

#ifdef DEBUG
			plugin::get()->get_interface()->logging()->warn("Started PAP timer");
#endif
		}

		bool on_lighthouse_freakout([[maybe_unused]] game::SndStartAliasInfo* info)
		{
			// only start this on cotd
			if (game::get_dvar_string("mapname") != "zombie_coast")
			{
				return false;
			}

			plugin::get()->get_interface()->scheduler()->once(&start_timer, scheduler::thread::game);
			return false;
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

		void update_timer()
		{
			if (timer.remaining() <= 0ms)
			{
				timer.stop();
				timer.set_remaining(0ms);
			}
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

		void draw_pap_timer()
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
			const auto pap_time = timer.format(timer.remaining(), draw_ms);

			// calculate the width
			const auto len = std::strlen(pap_time.c_str());
			const auto text_width = static_cast<float>(game::R_TextWidth(pap_time.c_str(), len, font));
			const auto final_width = text_width * scale;

			// factor in the anchor value
			apply_alignment(final_width, x);

			// draw game time
			game::rendering::text(
				pap_time.c_str(),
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
		static game::dvar_s* pl_drawPt =
			game::Dvar_RegisterBool("pl_drawPt", false, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ptMilliseconds =
			game::Dvar_RegisterBool("pl_ptMilliseconds", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ptShadow =
			game::Dvar_RegisterBool("pl_ptShadow", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ptFont =
			game::Dvar_RegisterString("pl_ptFont", "Large", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ptAlignment =
			game::Dvar_RegisterString("pl_ptAlignment", "Left", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ptScale =
			game::Dvar_RegisterFloat("pl_ptScale", 1.0f, 0.5f, 2.0f, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ptColor =
			game::Dvar_RegisterColor("pl_ptColor", 1.0f, 1.0f, 1.0f, 1.0f, game::DVAR_ARCHIVE, "");

		const auto x = static_cast<float>(*game::WindowWidth);
		static game::dvar_s* pl_ptX =
			game::Dvar_RegisterFloat("pl_ptX", 12.0f, 0.0f, x, game::DVAR_ARCHIVE, "");

		const auto y = static_cast<float>(*game::WindowHeight);
		static game::dvar_s* pl_ptY =
			game::Dvar_RegisterFloat("pl_ptY", 165.0f, 0.0f, y, game::DVAR_ARCHIVE, "");

		// category
		static auto* category = new settings::Category("PAP Timer (COTD)");
		settings::register_category(category);

		// toggle
		{
			draw_timer = new settings::Toggle("Enabled", "", "pl_drawPt");
			settings::register_setting(draw_timer, category);
		}

		// milliseconds
		{
			draw_millis = new settings::Toggle("Milliseconds", "", "pl_ptMilliseconds");
			settings::register_setting(draw_millis, category);
		}

		// shadow
		{
			draw_shadow = new settings::Toggle("Text Shadow", "", "pl_ptShadow");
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

				"pl_ptFont"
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

				"pl_ptAlignment"
			);
			settings::register_setting(timer_alignment, category);
		}

		// scale
		{
			timer_scale = new settings::PreciseSlider("Scale", "", "pl_ptScale", 0.1f, 0.5f);
			settings::register_setting(timer_scale, category);
		}

		// x
		{
			timer_x = new settings::PreciseSlider("X Position", "", "pl_ptX");
			settings::register_setting(timer_x, category);
		}

		// y
		{
			timer_y = new settings::PreciseSlider("Y Position", "", "pl_ptY");
			settings::register_setting(timer_y, category);
		}

		// color
		{
			timer_color = new settings::Color("Color", "", "pl_ptColor");
			settings::register_setting(timer_color, category);
		}

		initalized = true;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			renderer::add(draw_pap_timer);
			threader::add(watch_for_pauses);
			sound_monitor::listen("zmb_pap_lightning_1", on_lighthouse_freakout);
		}

		void on_game_shutdown() override
		{
			timer.stop();
			timer.set_remaining(0ms);
		}
	};
}

REGISTER_COMPONENT(pap_timer::component)

#endif
