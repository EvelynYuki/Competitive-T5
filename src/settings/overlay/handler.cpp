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

		bool handle_raw_input(HWND hwnd, LPARAM lParam) noexcept
		{
			// data
			UINT size = 0;
			if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam),
				RID_INPUT,
				nullptr,
				&size,
				sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1) || size == 0)
			{
				return false;
			}

			std::vector<BYTE> buffer(size);
			if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam),
				RID_INPUT,
				buffer.data(),
				&size,
				sizeof(RAWINPUTHEADER)) != size)
			{
				return false;
			}

			auto raw = reinterpret_cast<RAWINPUT*>(buffer.data());
			if (!raw || raw->header.dwType != RIM_TYPEMOUSE)
			{
				return false;
			}

			ImGuiIO& io = ImGui::GetIO();

			// mouse pos
			POINT p;
			if (GetCursorPos(&p) && ScreenToClient(hwnd, &p))
			{
				io.AddMousePosEvent(static_cast<float>(p.x), static_cast<float>(p.y));
			}

			// buttons
			const USHORT f = raw->data.mouse.usButtonFlags;
			if (f & RI_MOUSE_LEFT_BUTTON_DOWN)   io.AddMouseButtonEvent(0, true);
			if (f & RI_MOUSE_LEFT_BUTTON_UP)     io.AddMouseButtonEvent(0, false);
			if (f & RI_MOUSE_RIGHT_BUTTON_DOWN)  io.AddMouseButtonEvent(1, true);
			if (f & RI_MOUSE_RIGHT_BUTTON_UP)    io.AddMouseButtonEvent(1, false);
			if (f & RI_MOUSE_MIDDLE_BUTTON_DOWN) io.AddMouseButtonEvent(2, true);
			if (f & RI_MOUSE_MIDDLE_BUTTON_UP)   io.AddMouseButtonEvent(2, false);
			if (f & RI_MOUSE_BUTTON_4_DOWN)      io.AddMouseButtonEvent(3, true);
			if (f & RI_MOUSE_BUTTON_4_UP)        io.AddMouseButtonEvent(3, false);
			if (f & RI_MOUSE_BUTTON_5_DOWN)      io.AddMouseButtonEvent(4, true);
			if (f & RI_MOUSE_BUTTON_5_UP)        io.AddMouseButtonEvent(4, false);

			// wheel
			if (f & RI_MOUSE_WHEEL)
			{
				SHORT wheel = static_cast<SHORT>(raw->data.mouse.usButtonData);
				io.AddMouseWheelEvent(0.0f, static_cast<float>(wheel) / static_cast<float>(WHEEL_DELTA));
			}

			return (io.WantCaptureMouse || io.WantCaptureKeyboard);
		}

		LRESULT APIENTRY wnd_proc(const HWND hwnd, const UINT uMsg, const WPARAM wParam, const LPARAM lParam)
		{
			if (open)
			{
				// close the menu when they tab out, looks cleaner
				if (uMsg == WM_ACTIVATEAPP && wParam == FALSE)
				{
					open = false;
					set_overlay_pos = false;
					ImGui::GetIO().MouseDrawCursor = false;
					ReleaseCapture(); // give the mouse back to the game
				}

				if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
				{
					return TRUE;
				}

				// handle raw input
				if (raw_input && uMsg == WM_INPUT && handle_raw_input(hwnd, lParam))
				{
					return TRUE;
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

			HRESULT hwResult = d3d9->CreateDevice(
				D3DADAPTER_DEFAULT,
				D3DDEVTYPE_HAL,
				window,
				D3DCREATE_HARDWARE_VERTEXPROCESSING,
				&params,
				&device
			);
			if (FAILED(hwResult))
			{
				HRESULT swResult = d3d9->CreateDevice(
					D3DADAPTER_DEFAULT,
					D3DDEVTYPE_HAL,
					window,
					D3DCREATE_SOFTWARE_VERTEXPROCESSING,
					&params,
					&device
				);
				if (FAILED(swResult))
				{
					// hopefully we can get something out of this
					// it seems to be where people crash at
					const auto error = std::format(
						"CreateDevice failed: 0x{:08X}",
						static_cast<unsigned long>(swResult)
					);
					game::show_error(error);
				}

				return false;
			}

			hooks::hook_table = *reinterpret_cast<void***>(device);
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

		SetWindowLongPtr(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(orig_win_proc));
		destroy_directx();
	}
}

#endif
