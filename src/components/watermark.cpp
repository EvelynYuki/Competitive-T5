#include <std_include.hpp>

#include "renderer.hpp"
#include "game/rendering.hpp"

namespace watermark
{
	namespace
	{
		// in theory, right below the pluto watermark
		void draw_watermark()
		{
			if (!game::get_dvar_bool("cg_drawPluginWatermark"))
			{
				return;
			}

			game::Font_s* font = game::smallFont;
			if (!font)
			{
				return;
			}

			static auto* text = "Competitive-T5 " GIT_REVISION_STR;
			static auto scale = 0.75f;

			const auto screen_width = static_cast<float>(*game::WindowWidth);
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
