#include <std_include.hpp>

#include "config_window.hpp"
#include "config_options.hpp"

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
			if (registered)
			{
				return;
			}

			WNDCLASS wc = { };
			wc.lpfnWndProc = WindowProc;
			wc.hInstance = GetModuleHandle(nullptr);
			wc.lpszClassName = MOD_NAME "ConfigWindow";

			RegisterClass(&wc);
			registered = true;
		}
	}

	void init()
	{
		register_window_class();

		const int screen_width = GetSystemMetrics(SM_CXSCREEN);
		const int screen_height = GetSystemMetrics(SM_CYSCREEN);
		constexpr int window_width = 700;
		constexpr int window_height = 500;
		const int x = (screen_width - window_width) / 2;
		const int y = (screen_height - window_height) / 2;
		const DWORD style = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);

		HWND window = CreateWindowEx(
			0,
			MOD_NAME "ConfigWindow",
			MOD_NAME " Config",
			style,
			x, y, window_width, window_height,
			nullptr, nullptr, GetModuleHandle(nullptr), nullptr
		);

		d3d = Direct3DCreate9(D3D_SDK_VERSION);
		if (!d3d)
		{
			t5m::pluto()->logging()->error("Failed to create D3D.");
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
			t5m::pluto()->logging()->error("Failed to create D3D device.");
			return;
		}

		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGui::StyleColorsDark();
		ImGui_ImplWin32_Init(window);
		ImGui_ImplDX9_Init(device);

		{
			std::lock_guard<std::mutex> lock(mtx);
			handle = window;
			ready = true;
		}
		cv.notify_one();

		// make sure it was created
		if (handle == nullptr)
		{
			t5m::pluto()->logging()->error("Could not create config window.");
			return;
		}

		MSG msg;
		while (true)
		{
			while (PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}

			ImGui_ImplDX9_NewFrame();
			ImGui_ImplWin32_NewFrame();

			ImGui::NewFrame();
			config::options::render(window_width, window_height);
			ImGui::EndFrame();

			device->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
				D3DCOLOR_XRGB(55, 55, 55), 1.0f, 0);

			if (device->BeginScene() >= 0)
			{
				ImGui::Render();
				ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
				device->EndScene();
			}

			device->Present(nullptr, nullptr, nullptr, nullptr);
		}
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
			t5m::pluto()->logging()->error("Could not show config window.");
		}
	}
}