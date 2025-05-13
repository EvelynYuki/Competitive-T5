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
			// window title
			utils::memory::patch_string(0x9D839C, T5M_WINDOW_TITLE);

			// ingame console prefix
			utils::memory::patch_string(0x9C3FC4, T5M_CONSOLE_PREFIX);

			// zombies online motd orange text
			utils::memory::patch_string(0x9D375C, T5M_WATERMARK_SHORT);
		}

		void draw_watermark()
		{
			const float x = 7.0f;
			const float y = 32.0f;
			float scale = 0.80f;
			float color[4] = { 1.0f, 1.0f, 1.0f, 0.3f };
			game::draw_text(T5M_WATERMARK_SHORT, "fonts/smallfont", x, y, scale, color, true);
		}
	}

	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			// static strings such as the console, etc.
			patch_strings();

			// top left watermark
			scheduler::loop(draw_watermark, scheduler::renderer);
		}
	};
}

REGISTER_COMPONENT(watermark::component)