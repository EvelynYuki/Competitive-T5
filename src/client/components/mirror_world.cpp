#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "scheduler.hpp"

namespace mirror_world
{
	namespace
	{
		void hk_CL_SetupViewport()
		{
			game::vidConfig_t vc = vidConfig;
			
			// pass into all 3
			float aspect = *game::G_AspectRatio;
			int displayWidth = vc.displayWidth;
			int displayHeight = vc.displayHeight;

			int rendererStarted = *game::RendererStarted;
			game::ScreenPlacement* scrPlaceFullUnsafe = (game::ScreenPlacement*)0xC78E90;
			game::ScreenPlacement* scrPlaceFull = (game::ScreenPlacement*)0xC78E18;
			game::ScreenPlacement* scrPlace = (game::ScreenPlacement*)0xC78DA0;

			if (rendererStarted)
			{
				game::ScrPlace_SetupViewport(scrPlaceFullUnsafe, 0, 0, displayWidth, displayHeight, aspect);
				game::ScrPlace_SetupViewport(scrPlaceFull, 0, 0, displayWidth, displayHeight, aspect);
				game::ScrPlace_SetupViewport(scrPlace, 0, 0, displayWidth, displayHeight, aspect);
			}
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// 0x481F70
			Detours::X86::DetourFunction(0x481F70, (uintptr_t)hk_CL_SetupViewport);
		}
	};
}

REGISTER_COMPONENT(mirror_world::component)