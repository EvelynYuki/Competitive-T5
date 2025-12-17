#include <std_include.hpp>

#include "renderer.hpp"
#include "game/rendering.hpp"

#include <loader/component_loader.hpp>

namespace debug_indicator
{
	namespace
	{
		// centered on the bottom of the screen
		void draw_debug_indicator()
		{
			game::Font_s* font = game::smallFont;
			if (!font)
			{
				return;
			}

			constexpr auto* text = "THIS IS A DEBUG BUILD OF THE PLUGIN - DO NOT RELEASE!";
			constexpr auto scale = 0.75f;

			const auto screen_width = static_cast<float>(*game::WindowWidth);
			const auto screen_height = static_cast<float>(*game::WindowHeight);
			const auto text_width = game::R_TextWidth(text, 0, font) * scale;
			const auto text_height = game::rendering::R_TextHeight(font) * scale;
			const auto x = (screen_width - text_width) / 2.0f;
			const auto y = (screen_height - text_height) - 25.0f;

			const auto rainbow = game::rendering::get_rainbow_color(0.75f);
			const float color[4] = { rainbow.r, rainbow.g, rainbow.b, rainbow.a };

			game::rendering::text(text, font, x, y, scale, color, true);
		}
	}

	// yes, i need a reminder sometimes
	class component final : public generic_component
	{
	public:
		void on_startup() override
		{
			renderer::add(draw_debug_indicator);
		}
	};
}

REGISTER_COMPONENT(debug_indicator::component)
