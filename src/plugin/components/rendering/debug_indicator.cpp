#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/rendering/renderer.hpp>

namespace debug_indicator
{
	namespace
	{
		void draw_debug_indicator()
		{
			game::Font_s* font = game::smallFont;

			if (!font)
			{
				return;
			}

			constexpr auto* text = "THIS IS A DEBUG BUILD OF THE PLUGIN - DO NOT RELEASE!";
			constexpr auto scale = 0.75f;
			constexpr float color[4] = { 1.0f, 0.7f, 0.0f, 0.75f };

			const auto screen_width = static_cast<float>(*game::WindowWidth);
			const auto screen_height = static_cast<float>(*game::WindowHeight);
			const auto text_width = game::R_TextWidth(text, 0, font) * scale;
			const auto text_height = game::R_TextHeight(font) * scale;
			const auto x = (screen_width - text_width) / 2.0f;
			const auto y = (screen_height - text_height) - 25.0f;

			game::draw_text(text, font, x, y, scale, color, true);
		}
	}

	// yeah, i need a reminder sometimes
	class component final : public client_component
	{
	public:
		void on_startup() override
		{
#if GIT_DIRTY == 1
			renderer::add(draw_debug_indicator);
#endif
		}
	};
}

REGISTER_COMPONENT(debug_indicator::component)