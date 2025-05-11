#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include <utils/memory.hpp>

namespace branding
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
			utils::memory::patch_string(0x9D375C, T5M_WATERMARK_BASE);
		}

		void __cdecl T5M_DrawBranding(int localClientNum)
		{
			// draw the watermark
			game::Font_s* font = game::R_RegisterFont("fonts/smallfont", 1);

			if (!font)
			{
				return;
			}

			const float x = 7.0f;
			const float y = 30.0f;
			float scale = 0.85f;
			float color[4] = { 0.667f, 0.667f, 0.667f, 0.667f };
			float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.2f }; // fake text shadow

			game::R_AddCmdDrawText(
				T5M_WATERMARK_BASE,
				std::numeric_limits<int>::max(),
				font,
				x,
				y * scale,
				scale,
				scale,
				0.0,
				color,
				0
			);

			// draw text shadow
			game::R_AddCmdDrawText(
				T5M_WATERMARK_BASE,
				std::numeric_limits<int>::max(),
				font,
				x + 1,
				(y * scale) + 1,
				scale,
				scale,
				0.0,
				shadow_color,
				0
			);
		}

		void __declspec(naked) mfh_T5M_DrawBranding(void)
		{
			static DWORD dwRetn = 0x4075F9;
			_asm
			{
				push[esp] //localClientNum
				call T5M_DrawBranding
				add esp, 4

				jmp dwRetn
			}
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// static strings
			patch_strings();

			// top left watermark
			Detours::X86::DetourFunction(0x4075E8, (uintptr_t)&mfh_T5M_DrawBranding);
		}
	};
}

REGISTER_COMPONENT(branding::component)