#include <std_include.hpp>

#ifndef CT5_LITE

#include "renderer.hpp"

namespace watermark
{
	namespace
	{
		void draw_watermark()
		{
			game::Font_s* font = game::rendering::smallFont;
			if (!font)
			{
				return;
			}

#ifndef DEBUG
			constexpr auto* text = "CT5";
#else
			constexpr auto* text = "CT5 (DEBUG BUILD - DO NOT PLAY REAL GAMES WITH THIS)";
#endif

			constexpr float scale = 0.85f;

			constexpr float x = 5.0f;
			const auto y = (font->pixelHeight + 3.0f) * scale;
			constexpr float color[4] = { 1.0f, 1.0f, 1.0f, 0.3f };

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

#endif
