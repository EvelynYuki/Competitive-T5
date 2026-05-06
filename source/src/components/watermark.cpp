#include <std_include.hpp>

#ifndef CT5_LITE
#include "watermark.hpp"
#include "renderer.hpp"

namespace watermark
{
	namespace
	{
		void draw_watermark()
		{
			// so we don't annoy people
			if (!should_draw())
			{
				return;
			}

			game::Font_s* font = game::rendering::smallFont;
			if (!font)
			{
				return;
			}

			constexpr float color[4] = { 0.8f, 0.8f, 0.8f, 0.2f };
			constexpr auto* text = "CT5 " GIT_REVISION_STR;
			constexpr auto scale = 0.8f;

			const auto max_chars = std::strlen(text);
			const auto width = game::R_TextWidth(text, max_chars, font) * scale;
			const auto height = font->pixelHeight * scale;
			const auto x = (*game::WindowWidth - width) - 10.0f;
			const auto y = height + 30.0f;

			game::rendering::text(text, font, x, y, scale, color, false, false, 0.0f, game::rendering::TEXT_STYLE_SHADOW_NORMAL);
		}
	}

	bool should_draw()
	{
		const auto paused_or_frontend = game::is_paused() || game::in_main_menu();
		return paused_or_frontend && game::is_ingame();
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			renderer::add(draw_watermark);
		}
	};
}

REGISTER_COMPONENT(watermark::component)
#endif
