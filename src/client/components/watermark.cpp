#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/memory.hpp>

namespace watermark
{
	namespace
	{
#define VA_BUFFER_SIZE    1024
#define NUM_VA_BUFFERS    4

		char* CG_FormatString(const char* format, ...)
		{
			va_list args;
			int poolBase;
			unsigned int currentIndex;
			char* buffer;
			int written;

			poolBase = game::GetVABufferPool(1);
			currentIndex = *(unsigned int*)(poolBase + (VA_BUFFER_SIZE * NUM_VA_BUFFERS));
			*(unsigned int*)(poolBase + (VA_BUFFER_SIZE * NUM_VA_BUFFERS)) = (currentIndex + 1) % NUM_VA_BUFFERS;
			buffer = (char*)(poolBase + (currentIndex * VA_BUFFER_SIZE));
			va_start(args, format);

			/* console has a custom format so lets return something else */
			if (strcmp(format, "%s.%s.%d: %s> ") == 0)
			{
				written = _snprintf(buffer, VA_BUFFER_SIZE, "%s %s > ", T5M_WATERMARK_SHORT, T5M_CONSOLE_PREFIX);
			}
			else
			{
				written = _vsnprintf(buffer, VA_BUFFER_SIZE, format, args);
			}

			va_end(args);
			
			buffer[VA_BUFFER_SIZE - 1] = '\0';
			if (written >= VA_BUFFER_SIZE)
			{
				buffer[VA_BUFFER_SIZE - 1] = '\0';
				game::Com_Error(1, "Attempted to overrun string in call to va():", buffer);
			}

			return buffer;
		}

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
		void pre_load() override
		{
			// modify the console version string
			Detours::X86::DetourFunction(0x57cdd0, (uintptr_t)&CG_FormatString);

			// static strings such as the console, etc.
			patch_strings();

			// top left watermark
			scheduler::loop(draw_watermark, scheduler::renderer);
		}
	};
}

REGISTER_COMPONENT(watermark::component)