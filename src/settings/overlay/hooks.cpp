#include <std_include.hpp>

#ifndef CT5_LITE

#include "hooks.hpp"
#include "handler.hpp"
#include "overlay.hpp"

namespace overlay::hooks
{
	typedef HRESULT(APIENTRY* EndScene)(IDirect3DDevice9*);
	EndScene end_scene_hook = nullptr;

	typedef HRESULT(APIENTRY* Reset)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
	Reset reset_hook = nullptr;

	unsigned int* hook_table;

	namespace
	{
		bool create_window_hook(const uint16_t index, void** original, void* function)
		{
			assert(index >= 0 && original != NULL && function != NULL);

			if (
				const auto target = reinterpret_cast<void*>(hook_table[index]);
				MH_CreateHook(target, function, original) != MH_OK || MH_EnableHook(target) != MH_OK
			)
			{
				return false;
			}

			return true;
		}

		HRESULT APIENTRY end_scene_stub(IDirect3DDevice9* pDevice)
		{
			if (!handler::initialized)
			{
				handler::setup_menu(pDevice);
			}

			if (overlay::open)
			{
				handler::draw_menu();
			}

			return end_scene_hook(pDevice);
		}

		HRESULT APIENTRY reset_stub(IDirect3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
		{
			ImGui_ImplDX9_InvalidateDeviceObjects();
			const auto result = reset_hook(pDevice, pPresentationParameters);
			ImGui_ImplDX9_CreateDeviceObjects();
			return result;
		}
	}

	void init()
	{
		const auto end_scene = create_window_hook(
			42,
			reinterpret_cast<void**>(&end_scene_hook),
			end_scene_stub
		);
		if (!end_scene)
		{
			throw std::runtime_error("Couldn't hook EndScene()");
		}

		const auto reset = create_window_hook(
			16,
			reinterpret_cast<void**>(&reset_hook),
			reset_stub
		);
		if (!reset)
		{
			throw std::runtime_error("Couldn't hook Reset()");
		}
	}
}

#endif
