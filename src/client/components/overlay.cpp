#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include "game_monitor.hpp"
#include "box_tracker.hpp"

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
				if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
				{
					return TRUE;
				}

				ImGuiIO& io = ImGui::GetIO();

				switch (uMsg)
				{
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
			return CallWindowProc(o_WndProc, hwnd, uMsg, wParam, lParam);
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
				io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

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
			float alpha = 0.80f;
			ImVec4 bg_dark = ImVec4(0.05f, 0.05f, 0.05f, alpha);
			ImVec4 bg_medium = ImVec4(0.15f, 0.15f, 0.15f, alpha);
			ImVec4 bg_light = ImVec4(0.25f, 0.25f, 0.25f, alpha);
			ImVec4 accent = ImVec4(0.30f, 0.30f, 0.30f, alpha);
			ImVec4 white = ImVec4(1.00f, 1.00f, 1.00f, alpha);
			ImVec4 mid_white = ImVec4(0.55f, 0.55f, 0.55f, alpha);
			ImVec4 semi_white = ImVec4(0.85f, 0.85f, 0.85f, alpha);
			ImVec4 bg_darker = ImVec4(0.05f, 0.05f, 0.05f, alpha);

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
			game::dvar_s* dvar = game::GetDvar(dvar_name);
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
			ImGui::SameLine();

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
			game::dvar_s* dvar = game::GetDvar(dvar_name);
			dvar->limits.value.max = max; // set the max
			dvar->limits.value.min = min; // set the min
			float value = dvar->current.value;
			float original = value;

			// label
			ImGui::Text("%s", label);

			// slider
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			bool changed = ImGui::SliderFloat((std::string("##Slider_") + dvar_name).c_str(), &value, min, max, "%.2f");
			ImGui::PopItemWidth();

			// input directly below
			ImGui::SameLine();
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			changed |= ImGui::InputFloat((std::string("##Input_") + dvar_name).c_str(), &value, step, step_fast, "%.2f");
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
			ImGui::Text("Game Timer Settings");
			ImGui::Separator();
			ImGui::Spacing();

			// game timer toggle
			bool draw_game_timer = game::GetDvarInt("cg_drawGameTimer");
			if (ImGui::Checkbox("Enabled##draw_game_timer", &draw_game_timer))
			{
				game::SetDvarInt("cg_drawGameTimer", draw_game_timer ? 1 : 0);
			}

			if (draw_game_timer)
			{
				// game timer shadow
				bool game_timer_shadow = game::GetDvarInt("cg_gameTimerShadow");
				if (ImGui::Checkbox("Text Shadow##game_timer_shadow", &game_timer_shadow))
				{
					game::SetDvarInt("cg_gameTimerShadow", game_timer_shadow ? 1 : 0);
				}

				// game timer font
				const char* fonts[] =
				{ 
					"Large Debug", "Small Debug",
					"Extra Large", "Large", "Bold", "Normal", "Small"
				};
				dvar_combo("Font", "cg_gameTimerFont", fonts, IM_ARRAYSIZE(fonts));

				// game timer anchor
				const char* anchors[] = { "Left", "Right", "Center" };
				dvar_combo("Anchor", "cg_gameTimerAnchor", anchors, IM_ARRAYSIZE(anchors));

				// scale
				dvar_float_slider("Scale", "cg_gameTimerScale", 0.5f, 2.0f, 0.1f, 0.5f);

				// game timer x
				dvar_int_slider("X Position", "cg_gameTimerX", 0, window_width);

				// game timer y
				dvar_int_slider("Y Position", "cg_gameTimerY", 0, window_height);

				// game timer color
				ImGui::Spacing();
				ImGui::Text("Color");

				static float color[3] = { 1.0f, 1.0f, 1.0f };
				if (ImGui::ColorEdit3("##game_timer_color", color))
				{
					game::SetDvarFloatByName("cg_gameTimerColorR", color[0]);
					game::SetDvarFloatByName("cg_gameTimerColorG", color[1]);
					game::SetDvarFloatByName("cg_gameTimerColorB", color[2]);
				}
			}

			ImGui::Spacing();
			ImGui::Separator();
			ImGui::Text("Round Timer Settings");
			ImGui::Separator();
			ImGui::Spacing();

			// round timer toggle
			bool draw_round_timer = game::GetDvarInt("cg_drawRoundTimer");
			if (ImGui::Checkbox("Enabled##draw_round_timer", &draw_round_timer))
			{
				game::SetDvarInt("cg_drawRoundTimer", draw_round_timer ? 1 : 0);
			}

			if (draw_round_timer)
			{
				// round timer shadow
				bool round_timer_shadow = game::GetDvarInt("cg_roundTimerShadow");
				if (ImGui::Checkbox("Text Shadow##round_timer_shadow", &round_timer_shadow))
				{
					game::SetDvarInt("cg_roundTimerShadow", round_timer_shadow ? 1 : 0);
				}

				// round timer font
				const char* fonts[] =
				{
					"Large Debug", "Small Debug",
					"Extra Large", "Large", "Bold", "Normal", "Small"
				};
				dvar_combo("Font", "cg_roundTimerFont", fonts, IM_ARRAYSIZE(fonts));

				// round timer anchor
				const char* anchors[] = { "Left", "Right", "Center" };
				dvar_combo("Anchor", "cg_roundTimerAnchor", anchors, IM_ARRAYSIZE(anchors));

				// scale
				dvar_float_slider("Scale", "cg_roundTimerScale", 0.5f, 2.0f, 0.1f, 0.5f);

				// x coords
				dvar_int_slider("X Position", "cg_roundTimerX", 0, window_width);

				// y coords
				dvar_int_slider("Y Position", "cg_roundTimerY", 0, window_height);

				// round timer color
				ImGui::Spacing();
				ImGui::Text("Color");

				static float color[3] = { 1.0f, 1.0f, 1.0f };
				if (ImGui::ColorEdit3("##round_timer_color", color))
				{
					game::SetDvarFloatByName("cg_roundTimerColorR", color[0]);
					game::SetDvarFloatByName("cg_roundTimerColorG", color[1]);
					game::SetDvarFloatByName("cg_roundTimerColorB", color[2]);
				}
			}
		}

		void draw_box_tracker_settings(int window_width, int window_height)
		{
			// toggle
			ImGui::Text("Box Tracker Settings - Weapons");
			ImGui::Separator();
			ImGui::Spacing();

			// box tracker toggle
			bool draw_box_tracker = game::GetDvarInt("cg_drawBoxTracker");
			if (ImGui::Checkbox("Enabled##draw_box_tracker", &draw_box_tracker))
			{
				game::SetDvarInt("cg_drawBoxTracker", draw_box_tracker ? 1 : 0);
			}

			if (draw_box_tracker)
			{
				// hits on the current box
				bool draw_current_hits = game::GetDvarInt("cg_drawCurrentHits");
				if (ImGui::Checkbox("Show Current Hits", &draw_current_hits))
				{
					game::SetDvarInt("cg_drawCurrentHits", draw_current_hits ? 1 : 0);
				}

				// if we're wanting to track averages or not
				bool track_averages = box_tracker::track_averages;
				if (ImGui::Checkbox("Track Averages", &track_averages))
				{
					box_tracker::track_averages = track_averages;
				}
				if (ImGui::IsItemHovered())
				{
					ImGui::SetTooltip("Also known as the \"Finish Setup\" feature in Furret's box tracker.");
				}

				// weapon options
				box_tracker::draw_display_options();
				
				ImGui::Spacing();
				ImGui::Separator();
				ImGui::Text("Box Tracker Settings - Visual");
				ImGui::Separator();
				ImGui::Spacing();

				// shadow
				bool box_tracker_shadow = game::GetDvarInt("cg_boxTrackerShadow");
				if (ImGui::Checkbox("Text Shadow##box_tracker_shadow", &box_tracker_shadow))
				{
					game::SetDvarInt("cg_boxTrackerShadow", box_tracker_shadow ? 1 : 0);
				}

				// font
				const char* fonts[] =
				{
					"Large Debug", "Small Debug",
					"Extra Large", "Large", "Bold", "Normal", "Small"
				};
				dvar_combo("Font", "cg_boxTrackerFont", fonts, IM_ARRAYSIZE(fonts));

				// scale
				dvar_float_slider("Scale", "cg_boxTrackerScale", 0.5f, 2.0f, 0.1f, 0.5f);

				// x
				dvar_int_slider("X Position", "cg_boxTrackerX", 0, window_width);

				// y
				dvar_int_slider("Y Position", "cg_boxTrackerY", 0, window_height);

				// color
				ImGui::Spacing();
				ImGui::Text("Color");

				static float color[3] = { 1.0f, 1.0f, 1.0f };
				if (ImGui::ColorEdit3("##box_tracker_color", color))
				{
					game::SetDvarFloatByName("cg_boxTrackerColorR", color[0]);
					game::SetDvarFloatByName("cg_boxTrackerColorG", color[1]);
					game::SetDvarFloatByName("cg_boxTrackerColorB", color[2]);
				}
			}
		}

		void draw_tracker_settings(int window_width, int window_height)
		{
			// allow labels to be inverted
			bool reverse_labels = game::GetDvarInt("cg_reverseLabels");
			if (ImGui::Checkbox("Reverse Labels", &reverse_labels))
			{
				game::SetDvarInt("cg_reverseLabels", reverse_labels ? 1 : 0);
			}

			// vanilla fps counter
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

			// special round tracker
			bool show_special_rounds = game::GetDvarInt("cg_trackSpecialRounds");
			if (ImGui::Checkbox("Special Round Tracker", &show_special_rounds))
			{
				game::SetDvarInt("cg_trackSpecialRounds", show_special_rounds ? 1 : 0);
			}

			if (show_special_rounds)
			{
				game_monitor::draw_special_rounds();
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
			int window_width = *game::WindowWidth;
			int window_height = *game::WindowHeight;

			// calculate size relative to the window
			float size = 0.75f;
			float overlay_width = window_width * size;
			float overlay_height = window_height * size;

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
				if (ImGui::BeginTabItem("General"))
				{
					ImGui::Spacing();
					draw_general_settings(static_cast<float>(window_width), static_cast<float>(window_height));
					ImGui::EndTabItem();
				}

				// game and round timer settings
				if (ImGui::BeginTabItem("Timers"))
				{
					ImGui::Spacing();
					draw_timer_settings(static_cast<float>(window_width), static_cast<float>(window_height));
					ImGui::EndTabItem();
				}

				// box tracker settings
				if (ImGui::BeginTabItem("Box Tracker"))
				{
					ImGui::Spacing();
					draw_box_tracker_settings(static_cast<float>(window_width), static_cast<float>(window_height));
					ImGui::EndTabItem();
				}

				// ingame trackers
				if (ImGui::BeginTabItem("Trackers"))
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

			// closed from title close button
			// give the game control back
			if (!show_overlay)
			{
				set_overlay_pos = false;
				game::set_mouse_control(true);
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
		BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam)
		{
			DWORD window_pid = 0;
			GetWindowThreadProcessId(hwnd, &window_pid);

			if (window_pid == GetCurrentProcessId())
			{
				wchar_t title[256];
				GetWindowTextW(hwnd, title, sizeof(title) / sizeof(wchar_t));

				// make sure its not the debug console
				if (wcscmp(title, L"" T5M_WINDOW_TITLE) == 0)
				{
					*reinterpret_cast<HWND*>(lParam) = hwnd;
					return FALSE;
				}
			}

			return TRUE;
		}

		void init_overlay()
		{
			while (!window_selected)
			{
				HWND hwnd = nullptr;
				EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&hwnd));

				if (hwnd)
				{
					game_window = hwnd;
					window_selected = true;
				}
				else
				{
					Sleep(100);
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
				ImGui::GetIO().MouseDrawCursor = true;
			}
			else
			{
				ImGui::GetIO().MouseDrawCursor = false;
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
			// prevnt toggling overlay too early
			if (!imgui_initialized)
			{
				return;
			}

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
			else if (!(GetAsyncKeyState(VK_F9) & 1))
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

			// opening menu via F9 key
			scheduler::loop(check_toggle_key, scheduler::async);
        }
    };
}

REGISTER_COMPONENT(overlay::component)