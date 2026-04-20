#include <std_include.hpp>

#ifndef CT5_LITE

#include "handler.hpp"
#include "overlay.hpp"
#include "hooks.hpp"
#include "style.hpp"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace overlay::handler
{
	bool initialized = false;
	bool raw_input = false;

	namespace
	{
		// winapi
		HWND window = nullptr;
		WNDCLASSEX window_class = {};
		WNDPROC orig_win_proc = nullptr;

		// directx
		LPDIRECT3DDEVICE9 device = nullptr;
		LPDIRECT3D9 d3d9 = nullptr;

		LRESULT APIENTRY wnd_proc(const HWND hwnd, const UINT uMsg, const WPARAM wParam, const LPARAM lParam)
		{
			if (open)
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
				if (raw_input && uMsg == WM_INPUT)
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

			return CallWindowProc(orig_win_proc, hwnd, uMsg, wParam, lParam);
		}

		bool setup_window_class(const char* name)
		{
			// populate window class
			window_class.cbSize = sizeof(WNDCLASSEX);
			window_class.style = CS_HREDRAW | CS_VREDRAW;
			window_class.lpfnWndProc = DefWindowProc;
			window_class.cbClsExtra = 0;
			window_class.cbWndExtra = 0;
			window_class.hInstance = GetModuleHandle(NULL);
			window_class.hIcon = NULL;
			window_class.hIconSm = NULL;
			window_class.hCursor = NULL;
			window_class.hbrBackground = NULL;
			window_class.lpszMenuName = NULL;
			window_class.lpszClassName = name;

			// register
			if (!RegisterClassEx(&window_class))
			{
				return false;
			}

			return true;
		}

		/*void destroy_window_class()
		{
			UnregisterClass(window_class.lpszClassName, window_class.hInstance);
		}*/

		bool setup_window(const char* name)
		{
			window = CreateWindow(
				window_class.lpszClassName,
				name,
				WS_OVERLAPPEDWINDOW,
				0,
				0,
				100,
				100,
				0,
				0,
				window_class.hInstance,
				0
			);

			if (!window)
			{
				return false;
			}

			return true;
		}

		/*void destroy_window()
		{
			if (window)
			{
				DestroyWindow(window);
			}
		}*/

		bool setup_directx()
		{
			const auto handle = GetModuleHandle("d3d9.dll");
			if (!handle)
			{
				return false;
			}

			using CreateFn = LPDIRECT3D9(__stdcall*)(UINT);
			const auto create = reinterpret_cast<CreateFn>(GetProcAddress(
				handle,
				"Direct3DCreate9"
			));
			if (!create)
			{
				return false;
			}

			d3d9 = create(D3D_SDK_VERSION);
			if (!d3d9)
			{
				return false;
			}

			D3DPRESENT_PARAMETERS params = {};
			params.BackBufferWidth = 0;
			params.BackBufferHeight = 0;
			params.BackBufferFormat = D3DFMT_UNKNOWN;
			params.BackBufferCount = 0;
			params.MultiSampleType = D3DMULTISAMPLE_NONE;
			params.MultiSampleQuality = NULL;
			params.SwapEffect = D3DSWAPEFFECT_DISCARD;
			params.hDeviceWindow = window;
			params.Windowed = 1;
			params.Flags = NULL;
			params.FullScreen_RefreshRateInHz = 0;
			params.PresentationInterval = 0;

			auto deviceFlags = D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_DISABLE_DRIVER_MANAGEMENT;
			HRESULT result = d3d9->CreateDevice(
				D3DADAPTER_DEFAULT,
				D3DDEVTYPE_HAL,
				window,
				deviceFlags,
				&params,
				&device
			);
			if (FAILED(result))
			{
				// hopefully we can get something out of this
				// it seems to be where people crash at
				const auto error = std::format(
					"CreateDevice failed: 0x{:08X}",
					static_cast<unsigned long>(result)
				);
				game::show_error(error);
				return false;
			}

			hooks::hook_table = *reinterpret_cast<unsigned int**>(device);
			return true;
		}

		void destroy_directx()
		{
			if (device)
			{
				device->Release();
				device = NULL;
			}
		}
	}

	void setup_menu(IDirect3DDevice9* pDevice)
	{
		auto params = D3DDEVICE_CREATION_PARAMETERS{};
		pDevice->GetCreationParameters(&params);

		window = params.hFocusWindow;
		orig_win_proc = reinterpret_cast<WNDPROC>(
			SetWindowLongPtr(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(wnd_proc))
		);

		ImGui::CreateContext();
		style::apply();

		ImGui_ImplWin32_Init(window);
		ImGui_ImplDX9_Init(pDevice);

		initialized = true;
	}

	void draw_menu()
	{
		// force cursor on
		ImGuiIO& io = ImGui::GetIO();
		io.MouseDrawCursor = overlay::open;

		ImGui_ImplDX9_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		overlay::render();

		ImGui::EndFrame();
		ImGui::Render();
		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
	}

	void init()
	{
		raw_input = game::get_dvar_bool("raw_input");

		if (!setup_window_class("ct5WindowClass"))
		{
			throw std::runtime_error("Failed to create window class.");
		}

		if (!setup_window("CT5 Window"))
		{
			throw std::runtime_error("Failed to create window.");
		}

		if (!setup_directx())
		{
			throw std::runtime_error("Failed to create device.");
		}

		hooks::init();
	}

	void shutdown()
	{
		ImGui_ImplDX9_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();

		SetWindowLongPtr(*game::hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(orig_win_proc));

		destroy_directx();
	}
}

#endif
