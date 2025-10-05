#include <std_include.hpp>

#include <resource.hpp>
#include "window.hpp"
#include "options.hpp"
#include "config.hpp"
#include <plugin.hpp>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace config::window
{
	HWND handle = nullptr;
	std::mutex mtx;
	std::condition_variable cv;
	bool ready = false;

	IDirect3D9* d3d = nullptr;
	IDirect3DDevice9* device = nullptr;
	D3DPRESENT_PARAMETERS d3dpp = {};

	constexpr const char* WINDOW_CLASS_NAME = PLUGIN_NAME "Class";
	constexpr const char* WINDOW_TITLE = PLUGIN_NAME " Config";

	namespace
	{
		LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
		{
			if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
			{
				return TRUE;
			}

			switch (uMsg)
			{
			case WM_DESTROY:
				PostQuitMessage(0);
				return 0;
			case WM_CLOSE:
				ShowWindow(hwnd, SW_HIDE);
				return 0;
			}

			return DefWindowProc(hwnd, uMsg, wParam, lParam);
		}

		void register_window_class()
		{
			static bool registered = false;
			if (registered) return;

			HINSTANCE hInst = plugin::g_hInst;

			WNDCLASSEX wc = { };
			wc.cbSize = sizeof(wc);
			wc.style = CS_HREDRAW | CS_VREDRAW;
			wc.lpfnWndProc = WindowProc;
			wc.hInstance = hInst;
			wc.lpszClassName = WINDOW_CLASS_NAME;

			wc.hIcon = static_cast<HICON>(
				LoadImage(
					hInst,
					MAKEINTRESOURCE(ID_ICON),
					IMAGE_ICON,
					32, 32,
					LR_DEFAULTCOLOR
				)
			);

			wc.hIconSm = static_cast<HICON>(
				LoadImage(
					hInst,
					MAKEINTRESOURCE(ID_ICON),
					IMAGE_ICON,
					16, 16,
					LR_DEFAULTCOLOR
				)
			);

			RegisterClassEx(&wc);
			registered = true;
		}
	}

	void init()
	{
		if (ready)
		{
			return;
		}

		register_window_class();

		const int screen_width = GetSystemMetrics(SM_CXSCREEN);
		const int screen_height = GetSystemMetrics(SM_CYSCREEN);
		constexpr int window_width = 900;
		constexpr int window_height = 500;
		const int x = (screen_width - window_width) / 2;
		const int y = (screen_height - window_height) / 2;
		const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;

		HINSTANCE hInst = plugin::g_hInst;

		HWND window = CreateWindowEx(
			0,
			WINDOW_CLASS_NAME,
			WINDOW_TITLE,
			style,
			x, y, window_width, window_height,
			nullptr, nullptr, hInst, nullptr
		);

		if (!window)
		{
			const std::string error = std::format(
				"CreateWindowEx failed. ({})",
				GetLastError()
			);
			plugin::pluto()->logging()->error(error);
			return;
		}

		d3d = Direct3DCreate9(D3D_SDK_VERSION);
		if (!d3d)
		{
			const std::string error = std::format(
				"Failed to create D3D. ({})",
				GetLastError()
			);
			plugin::pluto()->logging()->error(error);
			return;
		}

		ZeroMemory(&d3dpp, sizeof(d3dpp));
		d3dpp.Windowed = TRUE;
		d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
		d3dpp.BackBufferFormat = D3DFMT_UNKNOWN;
		d3dpp.EnableAutoDepthStencil = TRUE;
		d3dpp.AutoDepthStencilFormat = D3DFMT_D16;

		if (FAILED(d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, window,
			D3DCREATE_HARDWARE_VERTEXPROCESSING, &d3dpp, &device)))
		{
			const std::string error = std::format(
				"Failed to create D3D device. ({})",
				GetLastError()
			);
			plugin::pluto()->logging()->error(error);
			return;
		}

		IMGUI_CHECKVERSION();
		ImGuiContext* plugin_context = ImGui::CreateContext();
		ImGui::SetCurrentContext(plugin_context);

		ImGui::StyleColorsDark();
		ImGui_ImplWin32_Init(window);
		ImGui_ImplDX9_Init(device);

		UINT dpi = GetDpiForWindow(window);
		float dpi_scale = dpi / 96.0f;

		ImGuiIO& io = ImGui::GetIO();
		io.FontGlobalScale = dpi_scale;

		{
			std::lock_guard<std::mutex> lock(mtx);
			handle = window;
			ready = true;
		}
		cv.notify_one();

		// make sure it was created
		if (handle == nullptr)
		{
			plugin::pluto()->logging()->error("Could not create config window.");
			return;
		}

		try
		{
			bool running = true;
			MSG msg;

			while (running)
			{
				// handle windows messages
				while (PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
				{
					if (msg.message == WM_QUIT)
					{
						running = false;
						break;
					}

					TranslateMessage(&msg);
					DispatchMessage(&msg);
				}

				if (!running)
					break;

				// device got lost
				HRESULT result = device->TestCooperativeLevel();
				if (result == D3DERR_DEVICELOST)
				{
					Sleep(100);
					continue;
				}
				else if (result == D3DERR_DEVICENOTRESET)
				{
					ImGui_ImplDX9_InvalidateDeviceObjects();
					if (FAILED(device->Reset(&d3dpp)))
					{
						plugin::pluto()->logging()->warn("D3D device reset failed.");
						continue;
					}
					ImGui_ImplDX9_CreateDeviceObjects();
				}

				ImGui_ImplDX9_NewFrame();
				ImGui_ImplWin32_NewFrame();

				ImGui::NewFrame();
				config::options::render();
				ImGui::Render();

				device->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
					D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);

				if (device->BeginScene() >= 0)
				{
					ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
					device->EndScene();
				}

				device->Present(nullptr, nullptr, nullptr, nullptr);
			}
		}
		catch (const std::exception& e)
		{
			std::string msg = "Exception in config window: " + std::string(e.what());
			plugin::pluto()->logging()->error(msg);
		}

		ImGui_ImplDX9_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext(plugin_context);

		if (device)
		{ 
			device->Release();
			device = nullptr; 
		}

		if (d3d)
		{
			d3d->Release();
			d3d = nullptr;
		}

		DestroyWindow(handle);
		handle = nullptr;
		ready = false;
	}

	void show()
	{
		if (handle == nullptr)
		{
			std::thread([] {
				init();
			}).detach();

			std::unique_lock<std::mutex> lock(mtx);
			cv.wait(lock, [] { return ready; });
		}

		if (handle)
		{
			ShowWindow(handle, SW_SHOW);
			SetForegroundWindow(handle);
		}
		else
		{
			plugin::pluto()->logging()->error("Could not show config window.");
			plugin::pluto()->logging()->error("Please check for any plugin error messages.");
		}
	}
}