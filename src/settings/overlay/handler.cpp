#include <std_include.hpp>

#ifndef CT5_LITE

#include "handler.hpp"
#include "overlay.hpp"
#include "font.hpp"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace overlay::handler
{
	bool initialized = false;
	bool raw_input_enabled = false;

	namespace
	{
		typedef HRESULT(APIENTRY* EndScene)(IDirect3DDevice9*);
		EndScene end_scene_hook = nullptr;

		typedef HRESULT(APIENTRY* Reset)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
		Reset reset_hook = nullptr;

		static IDirect3DDevice9* last_device = nullptr;

		WNDCLASSEX dx_window_class;
		HWND dx_hwnd;
		WNDPROC o_wnd_proc{};
		unsigned int* hook_table;

		// track overlay visibility across frames so we can restore capture/focus when closed
		static bool overlay_was_visible = false;

		LRESULT APIENTRY WndProc(const HWND hwnd, const UINT uMsg, const WPARAM wParam, const LPARAM lParam)
		{
			if (show_overlay)
			{
				// prevent potential mouse input deadlock
				switch (uMsg)
				{
				case WM_LBUTTONDOWN:
				case WM_RBUTTONDOWN:
				case WM_MBUTTONDOWN:
				case WM_XBUTTONDOWN:
					if (GetForegroundWindow() != hwnd)
					{
						SetForegroundWindow(hwnd);
						SetFocus(hwnd);
					}
					break;
				default:
					break;
				}

				// process imgui first
				if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
				{
					return TRUE;
				}

				const ImGuiIO& io = ImGui::GetIO();

				// gotta handle raw input explicitly
				if (raw_input_enabled && uMsg == WM_INPUT)
				{
					if (io.WantCaptureMouse || io.WantCaptureKeyboard)
					{
						UINT size = 0;
						if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER)) == 0 && size > 0)
						{
							std::vector<BYTE> raw_buffer;
							raw_buffer.resize(size);

							if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, raw_buffer.data(), &size, sizeof(RAWINPUTHEADER)) == size)
							{
								RAWINPUT* raw = reinterpret_cast<RAWINPUT*>(raw_buffer.data());
								if (raw && raw->header.dwType == RIM_TYPEMOUSE)
								{
									ImGuiIO& modifiable_io = const_cast<ImGuiIO&>(io);

									// update the imgui mouse position
									POINT mouse_pos;
									if (GetCursorPos(&mouse_pos) && ScreenToClient(hwnd, &mouse_pos))
									{
										modifiable_io.AddMousePosEvent(static_cast<float>(mouse_pos.x), static_cast<float>(mouse_pos.y));
									}

									const USHORT flags = raw->data.mouse.usButtonFlags;
									if (flags & RI_MOUSE_LEFT_BUTTON_DOWN)		modifiable_io.AddMouseButtonEvent(0, true);
									if (flags & RI_MOUSE_LEFT_BUTTON_UP)		modifiable_io.AddMouseButtonEvent(0, false);
									if (flags & RI_MOUSE_RIGHT_BUTTON_DOWN)		modifiable_io.AddMouseButtonEvent(1, true);
									if (flags & RI_MOUSE_RIGHT_BUTTON_UP)		modifiable_io.AddMouseButtonEvent(1, false);
									if (flags & RI_MOUSE_MIDDLE_BUTTON_DOWN)	modifiable_io.AddMouseButtonEvent(2, true);
									if (flags & RI_MOUSE_MIDDLE_BUTTON_UP)		modifiable_io.AddMouseButtonEvent(2, false);
									if (flags & RI_MOUSE_BUTTON_4_DOWN)			modifiable_io.AddMouseButtonEvent(3, true);
									if (flags & RI_MOUSE_BUTTON_4_UP)			modifiable_io.AddMouseButtonEvent(3, false);
									if (flags & RI_MOUSE_BUTTON_5_DOWN)			modifiable_io.AddMouseButtonEvent(4, true);
									if (flags & RI_MOUSE_BUTTON_5_UP)			modifiable_io.AddMouseButtonEvent(4, false);

									// we gotta be able to scroll
									if (flags & RI_MOUSE_WHEEL)
									{
										SHORT wheel = static_cast<SHORT>(raw->data.mouse.usButtonData);
										modifiable_io.AddMouseWheelEvent(0.0f, static_cast<float>(wheel) / static_cast<float>(WHEEL_DELTA));
									}

									// don't send it to the game
									return TRUE;
								}
							}
						}
					}
				}

				switch (uMsg)
				{
				case WM_MOUSEMOVE:
				case WM_MOUSEWHEEL:
				case WM_LBUTTONDOWN:
				case WM_LBUTTONUP:
				case WM_RBUTTONDOWN:
				case WM_RBUTTONUP:
				case WM_KEYDOWN:
				case WM_KEYUP:
					if (io.WantCaptureMouse || io.WantCaptureKeyboard)
					{
						return TRUE;
					}
					break;
				default:
					break;
				}
			}

			return CallWindowProc(o_wnd_proc, hwnd, uMsg, wParam, lParam);
		}

		void shutdown_imgui()
		{
			if (!initialized)
			{
				return;
			}

			SetWindowLongPtr(*game::hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(o_wnd_proc));

			ImGui_ImplDX9_Shutdown();
			ImGui_ImplWin32_Shutdown();
			ImGui::DestroyContext();

			initialized = false;
		}

		bool destroy_dx_window()
		{
			DestroyWindow(dx_hwnd);
			UnregisterClass(dx_window_class.lpszClassName, dx_window_class.hInstance);

			if (dx_hwnd)
			{
				return FALSE;
			}

			return TRUE;
		}

		bool create_dx_window()
		{
			dx_window_class.cbSize = sizeof(WNDCLASSEX);
			dx_window_class.style = CS_HREDRAW | CS_VREDRAW;
			dx_window_class.lpfnWndProc = DefWindowProc;
			dx_window_class.cbClsExtra = 0;
			dx_window_class.cbWndExtra = 0;
			dx_window_class.hInstance = GetModuleHandle(nullptr);
			dx_window_class.hIcon = nullptr;
			dx_window_class.hCursor = nullptr;
			dx_window_class.hbrBackground = nullptr;
			dx_window_class.lpszMenuName = nullptr;
			dx_window_class.lpszClassName = "MJ";
			dx_window_class.hIconSm = nullptr;

			RegisterClassEx(&dx_window_class);
			dx_hwnd = CreateWindow(
				dx_window_class.lpszClassName, "DirectX9 Window",
				WS_OVERLAPPEDWINDOW, 0, 0, 100, 100, NULL,
				NULL, dx_window_class.hInstance, NULL
			);

			if (!dx_hwnd)
			{
				return FALSE;
			}

			return TRUE;
		}

		bool init_dx()
		{
			if (!create_dx_window())
			{
				return FALSE;
			}

			const HMODULE d3d9_dll = GetModuleHandle("d3d9.dll");
			if (!d3d9_dll)
			{
				destroy_dx_window();
				return FALSE;
			}

			void* Direct3DCreate9 = GetProcAddress(d3d9_dll, "Direct3DCreate9");
			if (!Direct3DCreate9)
			{
				destroy_dx_window();
				return FALSE;
			}

			LPDIRECT3D9 Direct3D9 = static_cast<LPDIRECT3D9(__stdcall*)(uint32_t)>(Direct3DCreate9)(D3D_SDK_VERSION);
			if (!Direct3D9)
			{
				destroy_dx_window();
				return FALSE;
			}

			D3DDISPLAYMODE DisplayMode;
			if (Direct3D9->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &DisplayMode) < 0)
			{
				destroy_dx_window();
				return FALSE;
			}

			D3DPRESENT_PARAMETERS Params;
			Params.BackBufferWidth = 0;
			Params.BackBufferHeight = 0;
			Params.BackBufferFormat = DisplayMode.Format;
			Params.BackBufferCount = 0;
			Params.MultiSampleType = D3DMULTISAMPLE_NONE;
			Params.MultiSampleQuality = NULL;
			Params.SwapEffect = D3DSWAPEFFECT_DISCARD;
			Params.hDeviceWindow = dx_hwnd;
			Params.Windowed = 1;
			Params.EnableAutoDepthStencil = 0;
			Params.AutoDepthStencilFormat = D3DFMT_UNKNOWN;
			Params.Flags = NULL;
			Params.FullScreen_RefreshRateInHz = 0;
			Params.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

			LPDIRECT3DDEVICE9 Device;
			if (Direct3D9->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, dx_hwnd,
				D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_DISABLE_DRIVER_MANAGEMENT,
				&Params, &Device) < 0)
			{
				Direct3D9->Release();
				destroy_dx_window();
				return FALSE;
			}

			hook_table = static_cast<unsigned int*>(calloc(119, sizeof(unsigned int)));
			if (!hook_table)
			{
				return FALSE;
			}

			memcpy(hook_table, *reinterpret_cast<unsigned int**>(Device), 119 * sizeof(unsigned int));
			MH_Initialize();

			Direct3D9->Release();
			Direct3D9 = nullptr;

			Device->Release();
			Device = nullptr;

			destroy_dx_window();
			return TRUE;
		}

		bool create_window_hook(const uint16_t index, void** original, void* function)
		{
			assert(index >= 0 && original != NULL && function != NULL);

			if (const auto target = reinterpret_cast<void*>(hook_table[index]);
				MH_CreateHook(target, function, original) != MH_OK || MH_EnableHook(target) != MH_OK)
			{
				return false;
			}

			return true;
		}

		void set_style()
		{
			ImGuiStyle& style = ImGui::GetStyle();
			ImVec4* colors = style.Colors;

			const auto cursor_scale = style.MouseCursorScale;
			style.ScaleAllSizes(1.75f);
			style.MouseCursorScale = cursor_scale; // reset it back, cursor is affected by ScaleAllSizes

			// dark gray shades
			constexpr float alpha = 0.80f;
			constexpr auto bg_dark = ImVec4(0.05f, 0.05f, 0.05f, alpha);
			constexpr auto bg_medium = ImVec4(0.15f, 0.15f, 0.15f, alpha);
			constexpr auto bg_light = ImVec4(0.25f, 0.25f, 0.25f, alpha);
			constexpr auto accent = ImVec4(0.30f, 0.30f, 0.30f, alpha);
			constexpr auto white = ImVec4(1.00f, 1.00f, 1.00f, alpha);
			constexpr auto mid_white = ImVec4(0.55f, 0.55f, 0.55f, alpha);
			constexpr auto semi_white = ImVec4(0.85f, 0.85f, 0.85f, alpha);
			constexpr auto bg_darker = ImVec4(0.05f, 0.05f, 0.05f, alpha);

			// windows
			colors[ImGuiCol_WindowBg] = bg_dark;
			colors[ImGuiCol_ChildBg] = bg_dark;
			colors[ImGuiCol_PopupBg] = bg_medium;
			colors[ImGuiCol_Border] = bg_light;

			// title bars
			colors[ImGuiCol_TitleBg] = bg_dark;
			colors[ImGuiCol_TitleBgActive] = bg_medium;
			colors[ImGuiCol_TitleBgCollapsed] = bg_dark;

			// tabs
			colors[ImGuiCol_Tab] = bg_medium;
			colors[ImGuiCol_TabHovered] = bg_light;
			colors[ImGuiCol_TabActive] = accent;
			colors[ImGuiCol_TabUnfocused] = bg_medium;
			colors[ImGuiCol_TabUnfocusedActive] = accent;

			// buttons
			colors[ImGuiCol_Button] = bg_medium;
			colors[ImGuiCol_ButtonHovered] = bg_light;
			colors[ImGuiCol_ButtonActive] = accent;

			// frames (e.g. checkbox backgrounds, sliders)
			colors[ImGuiCol_FrameBg] = bg_medium;
			colors[ImGuiCol_FrameBgHovered] = bg_light;
			colors[ImGuiCol_FrameBgActive] = accent;

			// collapsing sections
			colors[ImGuiCol_Header] = bg_medium;
			colors[ImGuiCol_HeaderHovered] = bg_light;
			colors[ImGuiCol_HeaderActive] = accent;

			// scrollbar
			colors[ImGuiCol_ScrollbarBg] = bg_dark;
			colors[ImGuiCol_ScrollbarGrab] = bg_medium;
			colors[ImGuiCol_ScrollbarGrabHovered] = bg_light;
			colors[ImGuiCol_ScrollbarGrabActive] = accent;

			// text
			colors[ImGuiCol_Text] = white;
			colors[ImGuiCol_TextDisabled] = semi_white;

			// checkbox checks
			colors[ImGuiCol_CheckMark] = white;
			colors[ImGuiCol_SliderGrab] = mid_white;
			colors[ImGuiCol_SliderGrabActive] = semi_white;

			// round the window
			constexpr float rounding = 3;
			style.WindowRounding = rounding;
			style.FrameRounding = rounding;
			style.GrabRounding = rounding;
			style.TabRounding = rounding;
			style.ScrollbarRounding = rounding;
		}

		void init_imgui(IDirect3DDevice9* pDevice)
		{
			if (!initialized)
			{
				ImGui::CreateContext();
				ImGui::GetIO().WantCaptureMouse || ImGui::GetIO().WantTextInput || ImGui::GetIO().WantCaptureKeyboard;

				ImGuiIO& io = ImGui::GetIO(); (void)io;
				io.IniFilename = nullptr;
				io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
				io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

				// change the font
				io.Fonts->Clear();
				io.Fonts->AddFontFromMemoryCompressedBase85TTF(
					roboto_medium_compressed_data_base85,
					20.0f
				);

				ImGui_ImplWin32_Init(*game::hwnd);
				ImGui_ImplDX9_Init(pDevice);
				ImGui_ImplDX9_CreateDeviceObjects();

				// change default colors
				set_style();

				o_wnd_proc = reinterpret_cast<WNDPROC>(SetWindowLongPtr(*game::hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(WndProc)));
				initialized = true;
			}
		}

		void start_overlay(IDirect3DDevice9* pDevice)
		{
			// device recreation
			if (pDevice != last_device)
			{
				shutdown_imgui();
				last_device = pDevice;
			}

			// more potential mouse deadlock preventions
			if (overlay::show_overlay && !overlay_was_visible)
			{
				overlay_was_visible = true;
				if (*game::hwnd)
				{
					SetForegroundWindow(*game::hwnd);
					SetFocus(*game::hwnd);
				}
			}
			else if (!overlay::show_overlay && overlay_was_visible)
			{
				overlay_was_visible = false;
				ReleaseCapture();
				if (*game::hwnd)
				{
					SetForegroundWindow(*game::hwnd);
					SetFocus(*game::hwnd);
				}
			}

			if (*game::hwnd)
			{
				init_imgui(pDevice);
			}

			if (!initialized)
			{
				return;
			}

			ImGui_ImplDX9_NewFrame();
			ImGui_ImplWin32_NewFrame();
			ImGui::NewFrame();

			ImGui::GetIO().MouseDrawCursor = overlay::show_overlay;

			if (overlay::show_overlay)
			{
				overlay::draw_overlay();
			}

			ImGui::EndFrame();
			ImGui::Render();
			ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
		}

		HRESULT APIENTRY end_scene_stub(IDirect3DDevice9* pDevice)
		{
			try
			{
				start_overlay(pDevice);
			}
			catch (const std::exception& ex)
			{
				const auto msg = std::format("overlay error: {}", ex.what());
				plugin::get()->get_interface()->logging()->error(msg);
			}

			return end_scene_hook(pDevice);
		}

		// fixes the resize black screen
		HRESULT APIENTRY reset_stub(IDirect3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
		{
			ImGui_ImplDX9_InvalidateDeviceObjects();
			const HRESULT hr = reset_hook(pDevice, pPresentationParameters);

			if (SUCCEEDED(hr))
			{
				ImGui_ImplDX9_CreateDeviceObjects();
			}

			return hr;
		}

		bool init_hooks()
		{
			if (init_dx())
			{
				create_window_hook(42, reinterpret_cast<void**>(&end_scene_hook), end_scene_stub);
				create_window_hook(16, reinterpret_cast<void**>(&reset_hook), reset_stub);
				return TRUE;
			}

			return FALSE;
		}
	}

	void init()
	{
		raw_input_enabled = game::get_dvar_bool("raw_input");
		init_hooks();
	}
}

#endif
