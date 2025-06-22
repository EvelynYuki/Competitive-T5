#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/memory.hpp>

namespace watermark
{
	namespace
	{
		void patch_strings()
		{
			// console prefix
			char buffer[1025];
			snprintf(buffer, sizeof(buffer), "%s %s > ", T5M_WATERMARK_SHORT, T5M_CONSOLE_PREFIX);
			utils::memory::patch_string(0xA20774, buffer);

			// window title
			utils::memory::patch_string(0x9D839C, T5M_WINDOW_TITLE);

			// zombies online motd orange text
			utils::memory::patch_string(0x9D375C, T5M_WATERMARK_SHORT);
		}

		void draw_watermark()
		{
			game::Font_s* font = game::fonts::smallFont;

			if (!font)
			{
				return;
			}

			constexpr float scale = 0.75f;
			constexpr float x = 5;
			const float y = game::R_TextHeight(font) - 5;
			constexpr float color[4] = { 1.0f, 1.0f, 1.0f, 0.3f };
			game::draw_text(T5M_WATERMARK_SHORT, font, x, y, scale, color, true);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// static strings such as the window title
			patch_strings();

			// top left watermark
			scheduler::loop(draw_watermark, scheduler::renderer);
		}
	};
}

REGISTER_COMPONENT(watermark::component)