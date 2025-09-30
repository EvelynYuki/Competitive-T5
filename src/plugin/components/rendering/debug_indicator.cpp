#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/rendering/renderer.hpp>

namespace debug_indicator
{
	namespace
	{
		void draw_debug_indicator()
		{
			game::Font_s* font = smallFont;

			if (!font)
			{
				return;
			}

			constexpr auto scale = 0.75f;
			constexpr auto x = 12.0f;
			const auto y = game::R_TextHeight(font) + 3.0f;
			constexpr float color[4] = { 1.0f, 1.0f, 1.0f, 0.3f };
			game::draw_text("T5M DEBUG ENABLED", font, x, y, scale, color, true);
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
#if MOD_DEBUG >= 1
			renderer::add(draw_debug_indicator);
#endif
		}
	};
}

REGISTER_COMPONENT(debug_indicator::component)