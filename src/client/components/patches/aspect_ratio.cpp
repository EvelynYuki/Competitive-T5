#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include <utils/memory.hpp>

namespace aspect_ratio
{
	namespace
	{
		void __cdecl R_StoreWindowSettings(const game::GfxWindowParms* wndParms)
		{
			// make sure the aspect ratio dvar is set
			ASSERT(r_aspectRatio);

			// store window parameters into vidconfig
			vidConfig.sceneWidth = wndParms->sceneWidth;
			vidConfig.sceneHeight = wndParms->sceneHeight;
			vidConfig.displayWidth = wndParms->displayWidth;
			vidConfig.displayHeight = wndParms->displayHeight;
			vidConfig.displayFrequency = wndParms->hz;
			vidConfig.isFullscreen = wndParms->fullscreen;

			// set the window aspect ratio based on the aspect ratio setting
			switch (r_aspectRatio->current.integer)
			{
			case game::ASPECT_RATIO_AUTO:
			{
				// default to the window dimensions
				int monitorWidth = vidConfig.displayWidth;
				int monitorHeight = vidConfig.displayHeight;

				// use adapter native resolution if fullscreen and available
				if (vidConfig.isFullscreen && dx.adapterNativeIsValid)
				{
					monitorWidth = dx.adapterNativeWidth;
					monitorHeight = dx.adapterNativeHeight;
				}

				// calculate window aspect ratio from monitor dimensions
				vidConfig.aspectRatioWindow = static_cast<float>(monitorWidth) / static_cast<float>(monitorHeight);
				break;
			}

			case game::ASPECT_RATIO_STANDARD:
				// 4:3 aspect ratio
				vidConfig.aspectRatioWindow = ASPECT_RATIO(4, 3);
				break;

			case game::ASPECT_RATIO_16_9:
				// 16:9 aspect ratio
				vidConfig.aspectRatioWindow = ASPECT_RATIO(16, 9);
				break;

			case game::ASPECT_RATIO_16_10:
				// 16:10 aspect ratio
				vidConfig.aspectRatioWindow = ASPECT_RATIO(16, 10);
				break;

			default:
				// unknown aspect ratio value, crash with message
				ASSERT_MSG_VA(false, "unhandled case, aspectRatio = %i\n", r_aspectRatio->current.integer);
				break;
			}

			// make sure widescreen dvar is set
			ASSERT(com_wideScreen);

			// determine if the current aspect ratio is widescreen
			const bool isWidescreen = vidConfig.aspectRatioWindow != ASPECT_RATIO(4, 3);
			game::SetDvarBool(com_wideScreen, isWidescreen);

			// calculate scene pixel aspect ratio
			vidConfig.aspectRatioScenePixel = static_cast<float>(vidConfig.sceneHeight) * vidConfig.aspectRatioWindow
				/ static_cast<float>(vidConfig.sceneWidth);

			// calculate display pixel aspect ratio depending on fullscreen state
			if (vidConfig.isFullscreen)
			{
				vidConfig.aspectRatioDisplayPixel = static_cast<float>(dx.adapterFullscreenHeight) * vidConfig.aspectRatioWindow
					/ static_cast<float>(dx.adapterFullscreenWidth);
			}
			else
			{
				vidConfig.aspectRatioDisplayPixel = 1.0f;
			}

			// set tool mode flag if reflection probe generation is enabled
			vidConfig.isToolMode = r_reflectionProbeGenerate && r_reflectionProbeGenerate->current.enabled;
		}

		void __declspec(naked) hk_R_StoreWindowSettings(void)
		{
			_asm
			{
				push eax // wndParams
				call R_StoreWindowSettings
				pop eax
				retn
			}
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			Detours::X86::DetourFunction(0x6B68D0, (uintptr_t)&hk_R_StoreWindowSettings);
		}
	};
}

REGISTER_COMPONENT(aspect_ratio::component)