#include <std_include.hpp>

#ifndef CT5_LITE

#include "game_timer.hpp"
#include "renderer.hpp"
#include "settings/settings.hpp"

#include <utils/string.hpp>

namespace game_timer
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

	namespace
	{
		std::string get_formatted_time(bool with_ms)
		{
			const int level_time = *game::G_LevelTime;

			const auto time = static_cast<int64_t>(level_time) * 500000LL;
			const auto total_ms = time / 10000;

			const auto secs = total_ms / 1000;
			const int hours = static_cast<int>(secs / 3600);
			const int minutes = static_cast<int>((secs % 3600) / 60);
			const int seconds = static_cast<int>(secs % 60);
			const int millis = static_cast<int>(total_ms % 1000) / 10; // 2 digits

			static char buffer[128];

			if (hours > 0)
			{
				if (with_ms)
				{
					sprintf_s(buffer, "%d:%02d:%02d.%02d", hours, minutes, seconds, millis);
				}
				else
				{
					sprintf_s(buffer, "%d:%02d:%02d", hours, minutes, seconds);
				}
			}
			else if (minutes > 0)
			{
				if (with_ms)
				{
					sprintf_s(buffer, "%d:%02d.%02d", minutes, seconds, millis);
				}
				else
				{
					sprintf_s(buffer, "%d:%02d", minutes, seconds);
				}
			}
			else
			{
				if (with_ms)
				{
					sprintf_s(buffer, "0:%02d.%02d", seconds, millis);
				}
				else
				{
					sprintf_s(buffer, "0:%02d", seconds);
				}
			}

			return buffer;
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

		void draw_game_timer()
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
			const auto game_time = get_formatted_time(draw_ms);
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
			game::Dvar_RegisterFloat("pl_gtX", 12.0f, 0.0f, x, game::DVAR_ARCHIVE, "");

		const auto y = static_cast<float>(*game::WindowHeight);
		static game::dvar_s* pl_gtY =
			game::Dvar_RegisterFloat("pl_gtY", 75.0f, 0.0f, y, game::DVAR_ARCHIVE, "");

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

		initalized = true;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			renderer::add(draw_game_timer);
		}
	};
}

REGISTER_COMPONENT(game_timer::component)

#endif
