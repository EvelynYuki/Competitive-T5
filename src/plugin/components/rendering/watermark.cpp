#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>

namespace watermark
{
	namespace
	{
		void draw_watermark()
		{
			game::Font_s* font = smallFont;

			if (!font)
			{
				return;
			}

			constexpr float scale = 0.75f;
			constexpr float x = 5;
			const float y = game::R_TextHeight(font) - 5;
			constexpr float color[4] = { 1.0f, 1.0f, 1.0f, 0.3f };
			game::draw_text(T5M_NAME, font, x, y, scale, color, true);
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
#if T5M_DEBUG >= 1
			temp_scheduler::loop(draw_watermark, temp_scheduler::renderer);
#endif
		}
	};
}

REGISTER_COMPONENT(watermark::component)