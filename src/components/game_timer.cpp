#include <std_include.hpp>

#include "game_timer.hpp"

#include "renderer.hpp"
#include "game/rendering.hpp"
#include "settings/settings.hpp"

namespace game_timer
{
	bool initalized = false;

	static settings::Toggle* draw_timer;
	static settings::Toggle* draw_millis;
	static settings::Toggle* draw_shadow;
	static settings::Choice* timer_font;
	static settings::Choice* timer_orientiation;
	static settings::Slider* timer_scale;
	static settings::Slider* timer_x;
	static settings::Slider* timer_y;
	static settings::Color* timer_color;

	namespace
	{
		std::string get_formatted_time(bool with_ms)
		{
			const int level_time = *game::G_LevelTime;

			const auto time = static_cast<int64_t>(level_time) * 500000LL;
			const auto total_ms = time / 10000;
			const int hours = static_cast<int>(total_ms / (1000 * 60 * 60));
			const int minutes = static_cast<int>(total_ms % (1000 * 60 * 60) / (1000 * 60));
			const int seconds = static_cast<int>(total_ms % (1000 * 60) / 1000);

			static char buffer[128];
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
				sprintf_s(buffer, with_ms ? "%d" : "0:%02d", seconds);
			}

			return { buffer };
		}

		std::string get_formatted_time_ms(bool with_ms)
		{
			const int level_time = *game::G_LevelTime;

			// don't need to calculate if its still 0
			if (level_time == 0)
			{
				return { with_ms ? "00" : "" };
			}

			const auto time = static_cast<int64_t>(level_time) * 500000LL;
			const auto total_ms = time / 10000;
			const int milliseconds = static_cast<int>(total_ms % 1000 / 10); // 2 digits

			static char buffer[128];
			sprintf_s(buffer, "%02d", milliseconds);
			return { buffer };
		}

		void render()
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
			const auto ms_scale = 0.85f * scale;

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
			const auto game_time_ms = "." + get_formatted_time_ms(draw_ms);

			// calculate the positions since we will render the milliseconds separately
			const auto len = std::strlen(game_time.c_str());
			const auto ms_len = std::strlen(game_time_ms.c_str());

			const auto non_ms_width = static_cast<float>(game::R_TextWidth(game_time.c_str(), len, font));
			const auto game_time_ms_width = static_cast<float>(game::R_TextWidth(game_time_ms.c_str(), ms_len, font));

			const auto scaled_non_ms_width = non_ms_width * scale;
			const auto scaled_ms_width = draw_ms ? game_time_ms_width * ms_scale : 0;
			const auto total_width = scaled_non_ms_width + scaled_ms_width;

			// factor in the anchor value
			const auto orientation = timer_orientiation->get();
			if (std::strcmp(orientation, "Center") == 0)
			{
				x = x - total_width / 2.0f;
			}
			else if (std::strcmp(orientation, "Right") == 0)
			{
				x = x - total_width;
			}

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

			// draw ms
			if (draw_ms)
			{
				game::rendering::text(
					game_time_ms.c_str(),
					font,
					x + scaled_non_ms_width,
					(y * scale) - 1.0f,
					ms_scale,
					color,
					shadow
				);
			}
		}
	}

	void register_settings()
	{
		static game::dvar_s* pl_drawGt =
			game::Dvar_RegisterBool("pl_drawGt", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtMilliseconds =
			game::Dvar_RegisterBool("pl_gtMilliseconds", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtShadow =
			game::Dvar_RegisterBool("pl_gtShadow", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtFont =
			game::Dvar_RegisterString("pl_gtFont", "Large", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtOrientation =
			game::Dvar_RegisterString("pl_gtOrientation", "Left", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtScale =
			game::Dvar_RegisterFloat("pl_gtScale", 1.0f, 0.5f, 2.0f, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_gtColor =
			game::Dvar_RegisterColor("pl_gtColor", 1.0f, 1.0f, 1.0f, 1.0f, game::DVAR_ARCHIVE, "");

		const auto x = static_cast<float>(*game::WindowWidth);
		static game::dvar_s* pl_gtX =
			game::Dvar_RegisterFloat("pl_gtX", 12.0f, 0.0f, x, game::DVAR_ARCHIVE, "");

		const auto y = static_cast<float>(*game::WindowHeight);
		static game::dvar_s* pl_gtY =
			game::Dvar_RegisterFloat("pl_gtY", 60.0f, 0.0f, y, game::DVAR_ARCHIVE, "");

		// category
		static auto* game_timer = new settings::Category("Game Timer");
		settings::register_category(game_timer);

		// toggle
		{
			draw_timer = new settings::Toggle("Enabled", "", pl_drawGt);
			settings::register_setting(draw_timer, game_timer);
		}

		// milliseconds
		{
			draw_millis = new settings::Toggle("Milliseconds", "", pl_gtMilliseconds);
			settings::register_setting(draw_millis, game_timer);
		}

		// shadow
		{
			draw_shadow = new settings::Toggle("Text Shadow", "", pl_gtShadow);
			settings::register_setting(draw_shadow, game_timer);
		}

		// font
		{
			timer_font = new settings::Choice(
				"Font", "",

				{
					"Debug (Large)",
					"Debug (Small)",
					"Extra Large",
					"Large",
					"Bold",
					"Normal",
					"Small"
				},

				pl_gtFont
			);
			settings::register_setting(timer_font, game_timer);
		}

		// anchor
		{
			timer_orientiation = new settings::Choice(
				"Orientation", "",

				{
					"Left",
					"Center",
					"Right"
				},

				pl_gtOrientation
			);
			settings::register_setting(timer_orientiation, game_timer);
		}

		// scale
		{
			timer_scale = new settings::Slider("Scale", "", pl_gtScale, 0.1f, 0.5f);
			settings::register_setting(timer_scale, game_timer);
		}

		// x
		{
			timer_x = new settings::Slider("X Position", "", pl_gtX);
			settings::register_setting(timer_x, game_timer);
		}

		// y
		{
			timer_y = new settings::Slider("Y Position", "", pl_gtY);
			settings::register_setting(timer_y, game_timer);
		}

		// color
		{
			timer_color = new settings::Color("Color", "", pl_gtColor);
			settings::register_setting(timer_color, game_timer);
		}

		initalized = true;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			renderer::add(render);
		}
	};
}

REGISTER_COMPONENT(game_timer::component)
