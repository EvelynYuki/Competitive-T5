#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/string.hpp>

#define COMPONENT_WIDTH 200.0f
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace overlay
{
    namespace
    {
		typedef HRESULT(APIENTRY* EndScene) (IDirect3DDevice9*);
		EndScene oEndScene = NULL;

		typedef HRESULT(APIENTRY* Reset)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
		Reset oReset = NULL;

		typedef BOOL(WINAPI* GetCursorPos_t)(LPPOINT);
		GetCursorPos_t oGetCursorPos = nullptr;

		HWND game_window{};
		bool show_overlay = false;
		bool set_overlay_pos = false;

		WNDCLASSEX dx_WndwClass;
		HWND dx_hWnd;
		WNDPROC o_WndProc{};
		bool imgui_initialized = FALSE;
		static unsigned int* hook_table;

		LRESULT APIENTRY WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
		{
			if (show_overlay)
			{
				// let imgui handle window messages
				if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
				{
					return TRUE;
				}

				// we dont want them to be able to click things in the game
				if (uMsg)
				{
					switch (uMsg)
					{
					case WM_MOUSEMOVE:
					case WM_LBUTTONDOWN:
					case WM_LBUTTONUP:
					case WM_RBUTTONDOWN:
					case WM_RBUTTONUP:
					case WM_KEYDOWN:
					case WM_KEYUP:
						return FALSE;
					}
				}
			}

			return CallWindowProc(o_WndProc, hwnd, uMsg, wParam, lParam);
		}

		BOOL WINAPI hkGetCursorPos(LPPOINT lpPoint)
		{
			BOOL result = oGetCursorPos(lpPoint);

			if (show_overlay)
			{
				ImGui::GetIO().MouseDrawCursor = true;
			}

			return result;
		}


		bool DestroyDXWindow()
		{
			DestroyWindow(dx_hWnd);
			UnregisterClass(dx_WndwClass.lpszClassName, dx_WndwClass.hInstance);

			if (dx_hWnd != NULL)
			{
				return FALSE;
			}

			return TRUE;
		}

		bool CreateDXWindow()
		{
			dx_WndwClass.cbSize = sizeof(WNDCLASSEX);
			dx_WndwClass.style = CS_HREDRAW | CS_VREDRAW;
			dx_WndwClass.lpfnWndProc = DefWindowProc;
			dx_WndwClass.cbClsExtra = 0;
			dx_WndwClass.cbWndExtra = 0;
			dx_WndwClass.hInstance = GetModuleHandle(NULL);
			dx_WndwClass.hIcon = NULL;
			dx_WndwClass.hCursor = NULL;
			dx_WndwClass.hbrBackground = NULL;
			dx_WndwClass.lpszMenuName = NULL;
			dx_WndwClass.lpszClassName = "MJ";
			dx_WndwClass.hIconSm = NULL;

			RegisterClassEx(&dx_WndwClass);
			dx_hWnd = CreateWindow(
				dx_WndwClass.lpszClassName, "DirectX9 Window",
				WS_OVERLAPPEDWINDOW, 0, 0, 100, 100, NULL,
				NULL, dx_WndwClass.hInstance, NULL
			);

			if (dx_hWnd == NULL)
			{
				return FALSE;
			}

			return TRUE;
		}

		bool InitializeDX()
		{
			if (!CreateDXWindow())
			{
				return FALSE;
			}

			HMODULE d3d9_dll = GetModuleHandle("d3d9.dll");
			if (d3d9_dll == NULL)
			{
				DestroyDXWindow();
				return FALSE;
			}

			void* Direct3DCreate9 = GetProcAddress(d3d9_dll, "Direct3DCreate9");
			if (Direct3DCreate9 == NULL)
			{
				DestroyDXWindow();
				return FALSE;
			}

			LPDIRECT3D9 Direct3D9 = ((LPDIRECT3D9(__stdcall*)(uint32_t))(Direct3DCreate9))(D3D_SDK_VERSION);
			if (Direct3D9 == NULL)
			{
				DestroyDXWindow();
				return FALSE;
			}

			D3DDISPLAYMODE DisplayMode;
			if (Direct3D9->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &DisplayMode) < 0)
			{
				DestroyDXWindow();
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
			Params.hDeviceWindow = dx_hWnd;
			Params.Windowed = 1;
			Params.EnableAutoDepthStencil = 0;
			Params.AutoDepthStencilFormat = D3DFMT_UNKNOWN;
			Params.Flags = NULL;
			Params.FullScreen_RefreshRateInHz = 0;
			Params.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

			LPDIRECT3DDEVICE9 Device;
			if (Direct3D9->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, dx_hWnd,
				D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_DISABLE_DRIVER_MANAGEMENT,
				&Params, &Device) < 0)
			{
				Direct3D9->Release();
				DestroyDXWindow();
				return FALSE;
			}

			hook_table = (unsigned int*)::calloc(119, sizeof(unsigned int));
			if (hook_table == NULL)
			{
				return FALSE;
			}

			memcpy(hook_table, *(unsigned int**)Device, 119 * sizeof(unsigned int));
			MH_Initialize();
			Direct3D9->Release();
			Direct3D9 = NULL;
			Device->Release();
			Device = NULL;
			DestroyDXWindow();
			return TRUE;
		}

		bool CreateWindowHook(uint16_t Index, void** Original, void* Function)
		{
			assert(Index >= 0 && Original != NULL && Function != NULL);
			void* target = (void*)hook_table[Index];

			if (MH_CreateHook(target, Function, Original) != MH_OK || MH_EnableHook(target) != MH_OK)
			{
				return FALSE;
			}

			return TRUE;
		}

		bool InitImGui(IDirect3DDevice9* pDevice)
		{
			if (!imgui_initialized)
			{
				ImGui::CreateContext();
				ImGui::GetIO().WantCaptureMouse || ImGui::GetIO().WantTextInput || ImGui::GetIO().WantCaptureKeyboard;

				ImGuiIO& io = ImGui::GetIO(); (void)io;
				io.IniFilename = nullptr;
				io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

				ImGui_ImplWin32_Init(game_window);
				ImGui_ImplDX9_Init(pDevice);
				ImGui_ImplDX9_CreateDeviceObjects();

				o_WndProc = (WNDPROC)SetWindowLongPtr(game_window, GWLP_WNDPROC, (__int3264)(LONG_PTR)WndProc);
				imgui_initialized = true;

				return TRUE;
			}

			imgui_initialized = FALSE;
			return FALSE;
		}

		void set_style()
		{
			ImGuiStyle& style = ImGui::GetStyle();
			ImVec4* colors = style.Colors;

			// dark gray shades
			ImVec4 bg_dark = ImVec4(0.10f, 0.10f, 0.10f, 0.85f);
			ImVec4 bg_medium = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
			ImVec4 bg_light = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
			ImVec4 accent = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);
			ImVec4 white = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
			ImVec4 mid_white = ImVec4(0.55f, 0.55f, 0.55f, 1.00f);
			ImVec4 semi_white = ImVec4(0.85f, 0.85f, 0.85f, 1.00f);
			ImVec4 bg_darker = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);

			// windows
			colors[ImGuiCol_WindowBg] = bg_dark;
			colors[ImGuiCol_ChildBg] = bg_dark;
			colors[ImGuiCol_PopupBg] = bg_medium;
			colors[ImGuiCol_Border] = bg_light;

			// title bars
			colors[ImGuiCol_TitleBg] = bg_darker;
			colors[ImGuiCol_TitleBgActive] = bg_medium;
			colors[ImGuiCol_TitleBgCollapsed] = bg_darker;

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
			colors[ImGuiCol_CheckMark] = semi_white;
			colors[ImGuiCol_SliderGrab] = mid_white;
			colors[ImGuiCol_SliderGrabActive] = semi_white;

			// round the window
			float rounding = 3;
			style.WindowRounding = rounding;
			style.FrameRounding = rounding;
			style.GrabRounding = rounding;
			style.TabRounding = rounding;
			style.ScrollbarRounding = rounding;
		}

		void dvar_int_slider(const char* label, const char* dvar_name, int min, int max,
			int step = 1, int step_fast = 25)
		{
			game::dvar_t* dvar = game::GetDvar(dvar_name);
			dvar->limits.integer.max = max; // set the max
			dvar->limits.integer.min = min; // set the min
			int value = dvar->current.integer;
			int original = value;

			// label
			ImGui::Text("%s", label);

			// slider
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			bool changed = ImGui::SliderInt((std::string("##Slider_") + dvar_name).c_str(), &value, min, max);
			ImGui::PopItemWidth();

			// input directly below
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			changed |= ImGui::InputInt((std::string("##Input_") + dvar_name).c_str(), &value, step, step_fast);
			ImGui::PopItemWidth();

			if (changed && value != original)
			{
				// make sure they dont go too far
				if (value > max)
				{
					value = max;
				}

				if (value < min)
				{
					value = min;
				}

				dvar->current.integer = value;
				dvar->saved.integer = value;
				dvar->latched.integer = value;

				// not sure if its needed
				dvar->modified = true;
			}
		}

		void dvar_float_slider(const char* label, const char* dvar_name, float min, float max,
			float step = 0.5f, float step_fast = 1.0f)
		{
			game::dvar_t* dvar = game::GetDvar(dvar_name);
			dvar->limits.value.max = max; // set the max
			dvar->limits.value.min = min; // set the min
			float value = dvar->current.value;
			float original = value;

			// label
			ImGui::Text("%s", label);

			// slider
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			bool changed = ImGui::SliderFloat((std::string("##Slider_") + dvar_name).c_str(), &value, min, max);
			ImGui::PopItemWidth();

			// input directly below
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			changed |= ImGui::InputFloat((std::string("##Input_") + dvar_name).c_str(), &value, step, step_fast);
			ImGui::PopItemWidth();

			if (changed && value != original)
			{
				// make sure they dont go too far
				if (value > max)
				{
					value = max;
				}

				if (value < min)
				{
					value = min;
				}

				dvar->current.value = value;
				dvar->saved.value = value;
				dvar->latched.value = value;

				// not sure if its needed
				dvar->modified = true;
			}
		}

		void dvar_combo(const char* label, const char* dvar_name, const char* options[], int count)
		{
			// get current value
			const char* current_value = game::GetDvarString(dvar_name);
			int index = 0;

			// get the index of the current value
			for (int i = 0; i < count; i++)
			{
				if (utils::string::compare(current_value, options[i]))
				{
					index = i;
					break;
				}
			}

			// remember the original value index
			int original = index;

			// draw the label
			ImGui::Text("%s", label);

			// draw the option
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			if (ImGui::Combo((std::string("##Combo_") + dvar_name).c_str(), &index, options, count))
			{
				// only update if actually changed
				if (index != original)
				{
					game::SetDvarString(dvar_name, options[index]);
				}
			}
			ImGui::PopItemWidth();
		}

		void draw_timer_settings(int window_width, int window_height)
		{
			// game timer toggle
			bool draw_game_timer = game::GetDvarInt("cg_drawTimer");
			if (ImGui::Checkbox("Draw Game Timer", &draw_game_timer))
			{
				game::SetDvarInt("cg_drawTimer", draw_game_timer ? 1 : 0);
			}

			if (draw_game_timer)
			{
				// game timer orientation
				const char* values[] = { "left", "right", "center" };
				dvar_combo("Draw Orientation", "cg_timerOrientation", values, IM_ARRAYSIZE(values));

				// game timer x
				dvar_int_slider("X Position", "cg_timerX", 0, window_width);

				// game timer y
				dvar_int_slider("Y Position", "cg_timerY", 0, window_height);

				// scale
				dvar_float_slider("Scale", "cg_timerScale", 0.5f, 2.0f, 0.1f, 0.5f);

				ImGui::Spacing();
			}

			ImGui::Spacing();

			// round timer toggle
			bool draw_round_timer = game::GetDvarInt("cg_drawRoundTimer");
			if (ImGui::Checkbox("Draw Round Timer", &draw_round_timer))
			{
				game::SetDvarInt("cg_drawRoundTimer", draw_round_timer ? 1 : 0);
			}

			if (draw_round_timer)
			{
				// round timer orientation
				const char* values[] = { "left", "right", "center" };
				dvar_combo("Draw Orientation", "cg_roundTimerOrientation", values, IM_ARRAYSIZE(values));

				// x coords
				dvar_int_slider("X Position", "cg_roundTimerX", 0, window_width);

				// y coords
				dvar_int_slider("Y Position", "cg_roundTimerY", 0, window_height);

				// scale
				dvar_float_slider("Scale", "cg_roundTimerScale", 0.5f, 2.0f, 0.1f, 0.5f);

				ImGui::Spacing();
			}
		}

		void draw_tracker_settings(int window_width, int window_height)
		{
			// fps
			bool draw_fps = game::GetDvarInt("cg_drawFPS");
			if (ImGui::Checkbox("FPS Counter", &draw_fps))
			{
				game::SetDvarInt("cg_drawFPS", draw_fps ? 1 : 0);
			}

			// g_spawn
			bool draw_gspawn = game::GetDvarInt("cg_drawGSpawn");
			if (ImGui::Checkbox("G_Spawn Tracker", &draw_gspawn))
			{
				game::SetDvarInt("cg_drawGSpawn", draw_gspawn ? 1 : 0);
			}

			// claymores counter
			bool draw_claymores = game::GetDvarInt("cg_drawClaymores");
			if (ImGui::Checkbox("Claymores/Betties Tracker", &draw_claymores))
			{
				game::SetDvarInt("cg_drawClaymores", draw_claymores ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Because of how the game works, this will increase from other things such as grenades.");
			}

			// black screen
			bool draw_frame_time = game::GetDvarInt("cg_drawFrameTime");
			if (ImGui::Checkbox("Black Screen Tracker", &draw_frame_time))
			{
				game::SetDvarInt("cg_drawFrameTime", draw_frame_time ? 1 : 0);
			}

			// reset
			bool draw_reset = game::GetDvarInt("cg_drawReset");
			if (ImGui::Checkbox("Reset Tracker", &draw_reset))
			{
				game::SetDvarInt("cg_drawReset", draw_reset ? 1 : 0);
			}

			// box error
			bool draw_box_error = game::GetDvarInt("cg_drawBoxError");
			if (ImGui::Checkbox("Box Error Tracker", &draw_box_error))
			{
				game::SetDvarInt("cg_drawBoxError", draw_box_error ? 1 : 0);
			}
		}

		void draw_general_settings(int window_width, int window_height)
		{
			// game ids
			bool draw_identifier = game::GetDvarInt("cg_drawIdentifier");
			if (ImGui::Checkbox("Game Identifier", &draw_identifier))
			{
				game::SetDvarInt("cg_drawIdentifier", draw_identifier ? 1 : 0);
			}

			// fixed backspeed toggle
			bool fixed_backspeed = game::GetDvarInt("cg_fixedBackspeed");
			if (ImGui::Checkbox("Fixed Backspeed", &fixed_backspeed))
			{
				game::SetDvarInt("cg_fixedBackspeed", fixed_backspeed ? 1 : 0);
			}

			// knife lunge toggle
			bool knife_lunge = game::GetDvarBool("aim_automelee_enabled");
			if (ImGui::Checkbox("Knife Lunge", &knife_lunge))
			{
				game::SetDvarBool(game::GetDvar("aim_automelee_enabled"), knife_lunge ? 1 : 0);
			}

			// always dempsey toggle
			bool always_dempsey = game::GetDvarInt("cg_alwaysDempsey");
			if (ImGui::Checkbox("Always Dempsey", &always_dempsey))
			{
				game::SetDvarInt("cg_alwaysDempsey", always_dempsey ? 1 : 0);
			}
		}

		void draw_overlay()
		{
			RECT rect;
			if (!GetClientRect(game_window, &rect))
			{
				show_overlay = false;
				return;
			}

			int window_width = *game::WindowWidth;
			int window_height = *game::WindowHeight;

			// calculate size relative to the window
			float overlay_width = window_width * 0.5f;
			float overlay_height = window_height * 0.5f;

			ImVec2 overlay_size(overlay_width, overlay_height);

			// center position
			ImVec2 center_pos = ImVec2(
				(window_width - overlay_width) * 0.5f,
				(window_height - overlay_height) * 0.5f
			);

			ImGui::SetNextWindowSize(overlay_size, ImGuiCond_Always);

			// set position and size only once
			if (!set_overlay_pos)
			{
				ImGui::SetNextWindowPos(center_pos, ImGuiCond_Always);
				set_overlay_pos = true;
			}

			// set custom colors
			set_style();

			// title bar
			ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
			ImGui::Begin("T5-Mod Overlay", &show_overlay, window_flags);

			if (ImGui::BeginTabBar("MainTabs", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton))
			{
				// general settings tab
				if (ImGui::BeginTabItem("General Settings"))
				{
					ImGui::Spacing();
					draw_general_settings(static_cast<float>(window_width), static_cast<float>(window_height));
					ImGui::EndTabItem();
				}

				// game and round timer settings
				if (ImGui::BeginTabItem("Timer Settings"))
				{
					ImGui::Spacing();
					draw_timer_settings(static_cast<float>(window_width), static_cast<float>(window_height));
					ImGui::EndTabItem();
				}

				// ingame trackers
				if (ImGui::BeginTabItem("In-Game Trackers"))
				{
					ImGui::Spacing();
					draw_tracker_settings(static_cast<float>(window_width), static_cast<float>(window_height));
					ImGui::EndTabItem();
				}

				// about tab
				if (ImGui::BeginTabItem("About"))
				{
					ImGui::Spacing();
					ImGui::Text(T5M_WATERMARK_FULL);
					ImGui::Text("Build date: " __DATE__);
					ImGui::Text("https://gitlab.com/EvelynYuki/t5-mod");
					ImGui::Separator();
					ImGui::EndTabItem();
				}

				ImGui::EndTabBar();
			}

			ImGui::End();
		}

		void start_overlay(IDirect3DDevice9* pDevice)
		{
			if (!imgui_initialized)
			{
				InitImGui(pDevice);
			}

			ImGui_ImplDX9_NewFrame();
			ImGui_ImplWin32_NewFrame();
			ImGui::NewFrame();
			ImGui::GetIO().MouseDrawCursor = show_overlay;
			ImGui::GetIO().WantCaptureMouse = show_overlay;
			ImGui::GetIO().WantCaptureKeyboard = show_overlay;

			// draw the actual overlay
			if (show_overlay)
			{
				draw_overlay();
			}

			ImGui::EndFrame();
			ImGui::Render();
			ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
		}

		HRESULT APIENTRY MJEndScene(IDirect3DDevice9* pDevice)
		{
			start_overlay(pDevice);
			return oEndScene(pDevice);
		}

		// fixes the resize black screen
		HRESULT APIENTRY MJReset(IDirect3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
		{
			ImGui_ImplDX9_InvalidateDeviceObjects();
			HRESULT hr = oReset(pDevice, pPresentationParameters);

			if (SUCCEEDED(hr))
			{
				ImGui_ImplDX9_CreateDeviceObjects();
			}

			return hr;
		}

		bool init_dx_hooks()
		{
			if (InitializeDX())
			{
				CreateWindowHook(42, (void**)&oEndScene, MJEndScene);
				CreateWindowHook(16, (void**)&oReset, MJReset);
				return TRUE;
			}

			return FALSE;
		}

		bool window_selected = false;
		void init_overlay()
		{
			while (!window_selected)
			{
				DWORD ForegroundWindowProcessID;
				GetWindowThreadProcessId(GetForegroundWindow(), &ForegroundWindowProcessID);

				if (GetCurrentProcessId() == ForegroundWindowProcessID)
				{
					game_window = GetForegroundWindow();
					window_selected = true;
				}
			}
		}

		void toggle_overlay()
		{
			// toggle overlay rendering
			show_overlay = !show_overlay;

			// when enabling the overlay, make the game not want the mouse
			if (show_overlay)
			{
				game::set_mouse_control(false);
			}
			else
			{
				game::set_mouse_control(true);
				set_overlay_pos = false;
			}

			// auto pause the game to prevent any issues
			// also avoid pausing in the main menu
			if (show_overlay && *game::GamePaused != 4 && *game::G_LevelId != 5)
			{
				game::Cbuf_AddText(0, "pause");
			}
		}

		bool key_pressed = false;
		bool last_show_state = false;
        void check_toggle_key()
        {
			// are we closing? let's write the config then
			if (last_show_state != show_overlay)
			{
				last_show_state = show_overlay;

				if (!show_overlay)
				{
					game::Cbuf_AddText(0, "writeconfig config.cfg");
				}
			}

			if (!key_pressed && GetAsyncKeyState(VK_F9) & 1)
			{
				toggle_overlay();
				key_pressed = true;
			}
			else if (!GetAsyncKeyState(VK_F9) & 1)
			{
				key_pressed = false;
			}
        }
    }

    class component final : public client_component
    {
    public:
        void post_load() override
        {
            // overlay init
            MH_Initialize();
			init_overlay();
			init_dx_hooks();
            MH_EnableHook(MH_ALL_HOOKS);

			if (MH_CreateHook(&GetCursorPos, hkGetCursorPos, reinterpret_cast<void**>(&oGetCursorPos)) != MH_OK ||
				MH_EnableHook(&GetCursorPos) != MH_OK)
			{
				SHOW_ERROR("Failed to initialize T5-Mod Overlay.");
				ExitProcess(0);
			}

            // overlay toggle command
            game::cmd_function_s* funcs = new game::cmd_function_s[1];
            game::Cmd_AddCommand("overlay", toggle_overlay, &funcs[0]);

			// opening menu via F9 key
			scheduler::loop(check_toggle_key, scheduler::async);
        }
    };
}

REGISTER_COMPONENT(overlay::component)