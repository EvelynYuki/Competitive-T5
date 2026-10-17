#include <std_include.hpp>

#include "callbacks.hpp"

namespace components::watermark
{
	namespace
	{
		bool should_draw()
		{
			const auto paused_or_frontend = game::is_paused() || game::get_game_type() == game::GAMETYPE_FRONTEND;
			return paused_or_frontend && game::is_ingame();
		}

		void draw_watermark()
		{
		#ifndef STAGING_BUILD
			// so we don't annoy people
			if (!should_draw())
			{
				return;
			}
		#endif

			game::structs::Font_s* font = game::rendering::smallFont;
			if (!font)
			{
				return;
			}

		#ifndef STAGING_BUILD
			constexpr auto* text = "CT5 " GIT_REVISION_STR;
			constexpr float color[4] = { 0.8f, 0.8f, 0.8f, 0.2f };
		#else
			constexpr auto* text = "CT5 " GIT_REVISION_STR " (TEST BUILD - NOT INTENDED FOR REAL GAMES)";
			const auto rainbow = game::rendering::get_rainbow_color(0.2f);
			const float color[4] = { rainbow.r, rainbow.g, rainbow.b, rainbow.a };
		#endif

			constexpr auto scale = 0.8f;
			const auto max_chars = std::strlen(text);
			const auto width = game::funcs::R_TextWidth(text, max_chars, font) * scale;
			const auto height = font->pixelHeight * scale;
			const auto x = (game::vars::vidConfig->displayWidth - width) - 10.0f;
			const auto y = height + 30.0f;

			game::rendering::text(text, font, x, y, scale, color, false, false, 0.0f, game::rendering::TEXT_STYLE_SHADOW_NORMAL);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			callbacks::on_render(draw_watermark);
		}
	};
}

REGISTER_COMPONENT(components::watermark::component)
