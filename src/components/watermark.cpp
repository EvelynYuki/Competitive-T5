#include <std_include.hpp>

#include "renderer.hpp"
#include "game/rendering.hpp"

#include <loader/component_loader.hpp>

namespace watermark
{
	namespace
	{
		// in theory, right below the pluto watermark
		void draw_watermark()
		{
			game::Font_s* font = game::smallFont;
			if (!font)
			{
				return;
			}

			static auto* text = "Competitive-T5 " GIT_REVISION_STR;
			static auto scale = 0.75f;

			const auto screen_width = static_cast<float>(*game::WindowWidth);
			const auto screen_height = static_cast<float>(*game::WindowHeight);
			const auto text_width = game::R_TextWidth(text, 0, font) * scale;
			const auto text_height = game::rendering::R_TextHeight(font) * scale;
			const auto x = screen_width - text_width - 10.0f;
			const auto y = text_height + 30.0f;

			// make it rainbow, constantly changes
			const auto rainbow = game::rendering::get_rainbow_color(0.75f);
			const float color[4] = { rainbow.r, rainbow.g, rainbow.b, rainbow.a };

			game::rendering::text(text, font, x, y, scale, color, true);
		}
	}

	class component final : public generic_component
	{
	public:
		void on_startup() override
		{
			renderer::add(draw_watermark);
		}
	};
}

REGISTER_COMPONENT(watermark::component)
