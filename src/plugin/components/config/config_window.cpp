#include <std_include.hpp>

#include <plugin.hpp>
#include "config_window.hpp"

namespace config_window
{
	HWND handle = nullptr;
	std::mutex mtx;
	std::condition_variable cv;
	bool ready = false;

	namespace
	{
		LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
		{
			switch (uMsg)
			{
			case WM_DESTROY:
				PostQuitMessage(0);
				return 0;
			case WM_CLOSE:
				DestroyWindow(hwnd);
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
		constexpr int width = 500;
		constexpr int height = 300;
		const int x = (screen_width - width) / 2;
		const int y = (screen_height - height) / 2;

		HWND window = CreateWindowEx(
			0,
			MOD_NAME "ConfigWindow",
			MOD_NAME " Config",
			WS_OVERLAPPEDWINDOW,
			x, y, width, height,
			nullptr, nullptr, GetModuleHandle(nullptr), nullptr
		);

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
		while (GetMessage(&msg, nullptr, 0, 0))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		// the window closed
		{
			std::lock_guard<std::mutex> lock(mtx);
			handle = nullptr;
			ready = false;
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
			t5m::pluto()->logging()->error("Could not re-create config window.");
		}
	}
}