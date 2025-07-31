#include <std_include.hpp>

#include "config_options.hpp"
#include <plugin.hpp>

#include <utils/string.hpp>

#define COMPONENT_WIDTH 200.0f

namespace config::options
{
	namespace
	{
		void set_style()
		{
			ImGuiStyle& style = ImGui::GetStyle();
			ImVec4* colors = style.Colors;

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
			colors[ImGuiCol_CheckMark] = semi_white;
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

		void dvar_int_slider(const char* label, const char* dvar_name, int min, const int max,
			int step = 1, int step_fast = 25)
		{
			game::dvar_s* dvar = game::GetDvar(dvar_name);
			dvar->limits.integer.max = max; // set the max
			dvar->limits.integer.min = min; // set the min
			int value = dvar->current.integer;
			const int original = value;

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
			const float original = value;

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

		void dvar_combo(const char* label, const char* dvar_name, const char* options[], const int count)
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
			const int original = index;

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

		void draw_timer_settings(const int window_width, const int window_height)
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
				// milliseconds
				bool game_timer_ms = game::GetDvarInt("cg_gameTimerMs");
				if (ImGui::Checkbox("Show Milliseconds##game_timer_ms", &game_timer_ms))
				{
					game::SetDvarInt("cg_gameTimerMs", game_timer_ms ? 1 : 0);
				}

				// shadow
				bool game_timer_shadow = game::GetDvarInt("cg_gameTimerShadow");
				if (ImGui::Checkbox("Text Shadow##game_timer_shadow", &game_timer_shadow))
				{
					game::SetDvarInt("cg_gameTimerShadow", game_timer_shadow ? 1 : 0);
				}

				// font
				const char* fonts[] =
				{
					"Large Debug", "Small Debug",
					"Extra Large", "Large", "Bold", "Normal", "Small"
				};
				dvar_combo("Font", "cg_gameTimerFont", fonts, IM_ARRAYSIZE(fonts));

				// anchor
				const char* anchors[] = { "Left", "Right", "Center" };
				dvar_combo("Anchor", "cg_gameTimerAnchor", anchors, IM_ARRAYSIZE(anchors));

				// scale
				dvar_float_slider("Scale", "cg_gameTimerScale", 0.5f, 2.0f, 0.1f, 0.5f);

				// x
				dvar_int_slider("X Position", "cg_gameTimerX", 0, window_width);

				// y
				dvar_int_slider("Y Position", "cg_gameTimerY", 0, window_height);

				// color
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
				// milliseconds
				bool round_timer_ms = game::GetDvarInt("cg_roundTimerMs");
				if (ImGui::Checkbox("Show Milliseconds##round_timer_ms", &round_timer_ms))
				{
					game::SetDvarInt("cg_roundTimerMs", round_timer_ms ? 1 : 0);
				}

				// pausing
				bool pause_round_timer = game::GetDvarInt("cg_pauseRoundTimer");
				if (ImGui::Checkbox("Pause on Round End##round_timer_ms", &pause_round_timer))
				{
					game::SetDvarInt("cg_pauseRoundTimer", pause_round_timer ? 1 : 0);
				}

				// shadow
				bool round_timer_shadow = game::GetDvarInt("cg_roundTimerShadow");
				if (ImGui::Checkbox("Text Shadow##round_timer_shadow", &round_timer_shadow))
				{
					game::SetDvarInt("cg_roundTimerShadow", round_timer_shadow ? 1 : 0);
				}

				// font
				const char* fonts[] =
				{
					"Large Debug", "Small Debug",
					"Extra Large", "Large", "Bold", "Normal", "Small"
				};
				dvar_combo("Font", "cg_roundTimerFont", fonts, IM_ARRAYSIZE(fonts));

				// anchor
				const char* anchors[] = { "Left", "Right", "Center" };
				dvar_combo("Anchor", "cg_roundTimerAnchor", anchors, IM_ARRAYSIZE(anchors));

				// scale
				dvar_float_slider("Scale", "cg_roundTimerScale", 0.5f, 2.0f, 0.1f, 0.5f);

				// x
				dvar_int_slider("X Position", "cg_roundTimerX", 0, window_width);

				// y
				dvar_int_slider("Y Position", "cg_roundTimerY", 0, window_height);

				// color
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

		void draw_tracker_settings()
		{
			// allow labels to be inverted
			bool reverse_labels = game::GetDvarInt("cg_reverseLabels");
			if (ImGui::Checkbox("Reverse Labels", &reverse_labels))
			{
				game::SetDvarInt("cg_reverseLabels", reverse_labels ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("This will invert the position of labels on each tracker.");
			}

			// vanilla fps counter
			bool draw_fps = game::GetDvarInt("cg_drawFPS");
			if (ImGui::Checkbox("FPS Counter", &draw_fps))
			{
				game::SetDvarInt("cg_drawFPS", draw_fps ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Toggles the vanilla FPS counter.");
			}

			// black screen
			bool draw_frame_time = game::GetDvarInt("cg_drawFrameTime");
			if (ImGui::Checkbox("Black Screen Tracker", &draw_frame_time))
			{
				game::SetDvarInt("cg_drawFrameTime", draw_frame_time ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Displays the exact time remaining til the 25d black screen.");
			}

			// reset
			bool draw_reset = game::GetDvarInt("cg_drawReset");
			if (ImGui::Checkbox("Reset Tracker", &draw_reset))
			{
				game::SetDvarInt("cg_drawReset", draw_reset ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Displays an estimated time remaining til the reset.");
			}

			// box error
			bool draw_box_error = game::GetDvarInt("cg_drawBoxError");
			if (ImGui::Checkbox("Box Error Tracker", &draw_box_error))
			{
				game::SetDvarInt("cg_drawBoxError", draw_box_error ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Displays box hits remaining til the box error.");
			}

			// drops tracker
			bool draw_drops_grabbed = game::GetDvarInt("cg_drawDropsGrabbed");
			if (ImGui::Checkbox("Drops Grabbed Tracker", &draw_drops_grabbed))
			{
				game::SetDvarInt("cg_drawDropsGrabbed", draw_drops_grabbed ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Displays the amount of drops you have grabbed this round.");
			}

			// g_spawn
			bool draw_gspawn = game::GetDvarInt("cg_drawGSpawn");
			if (ImGui::Checkbox("G_Spawn Tracker", &draw_gspawn))
			{
				game::SetDvarInt("cg_drawGSpawn", draw_gspawn ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Displays the entity counter towards the G_Spawn error.");
			}

			// claymores counter
			bool draw_claymores = game::GetDvarInt("cg_drawClaymores");
			if (ImGui::Checkbox("Claymores/Betties Tracker", &draw_claymores))
			{
				game::SetDvarInt("cg_drawClaymores", draw_claymores ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Displays the current amount of claymores on the map.");
			}

			// velocity
			bool draw_velocity = game::GetDvarInt("cg_drawVelocity");
			if (ImGui::Checkbox("Velocity Tracker", &draw_velocity))
			{
				game::SetDvarInt("cg_drawVelocity", draw_velocity ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Displays the current and max reached velocity.");
			}
		}

		void draw_general_settings()
		{
			// game ids
			bool draw_identifier = game::GetDvarInt("cg_drawIdentifier");
			if (ImGui::Checkbox("Game Identifier", &draw_identifier))
			{
				game::SetDvarInt("cg_drawIdentifier", draw_identifier ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Displays information to prevent patching and splicing.");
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
			bool always_first_char = game::GetDvarInt("cg_alwaysFirstCharacter");
			if (ImGui::Checkbox("Always First Character", &always_first_char))
			{
				game::SetDvarInt("cg_alwaysFirstCharacter", always_first_char ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Sets your character to Dempsey/JFK/Sarah after a map restart.");
			}

			// mule kick toggle
			bool mule_kick = game::GetDvarInt("cg_enableMuleKick");
			if (ImGui::Checkbox("Enable Mule Kick", &mule_kick))
			{
				game::SetDvarInt("cg_enableMuleKick", mule_kick ? 1 : 0);
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Takes effect after a map restart.");
			}

			// mute character voices
			bool mute_character_voices = game::GetDvarInt("cg_muteCharacterVoices");
			if (ImGui::Checkbox("Mute Character Voices", &mute_character_voices))
			{
				game::SetDvarInt("cg_muteCharacterVoices", mute_character_voices ? 1 : 0);
			}

			// mute zombie screams
			bool mute_zombie_screams = game::GetDvarInt("cg_muteZombieScreams");
			if (ImGui::Checkbox("Mute Zombie Screams", &mute_zombie_screams))
			{
				game::SetDvarInt("cg_muteZombieScreams", mute_zombie_screams ? 1 : 0);
			}

			// mute excavator alarms
			bool mute_excavator_alarms = game::GetDvarInt("cg_muteExcavatorAlarms");
			if (ImGui::Checkbox("Mute Excavator Alarms", &mute_excavator_alarms))
			{
				game::SetDvarInt("cg_muteExcavatorAlarms", mute_excavator_alarms ? 1 : 0);
			}
		}

	}

	void render(const int window_width, const int window_height)
	{
		constexpr float size = 0.95f;
		const float overlay_width = window_width * size;
		const float overlay_height = window_height * size;

		const ImVec2 overlay_size(overlay_width, overlay_height);

		// center position
		const auto center_pos = ImVec2(
			(window_width - overlay_width) * 0.5f,
			(window_height - overlay_height) * 0.5f
		);

		ImGui::SetNextWindowSize(overlay_size, ImGuiCond_Always);

		// set position and size only once
		ImGui::SetNextWindowPos(center_pos, ImGuiCond_Always);

		// set custom colors
		set_style();

		// title bar
		constexpr ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
		ImGui::Begin("T5-Mod Overlay", nullptr, window_flags);

		if (ImGui::BeginTabBar("MainTabs", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton))
		{
			// general settings tab
			if (ImGui::BeginTabItem("General"))
			{
				ImGui::Spacing();
				draw_general_settings();
				ImGui::EndTabItem();
			}

			// game and round timer settings
			if (ImGui::BeginTabItem("Timers"))
			{
				ImGui::Spacing();
				draw_timer_settings(static_cast<float>(window_width), static_cast<float>(window_height));
				ImGui::EndTabItem();
			}

			// ingame trackers
			if (ImGui::BeginTabItem("Trackers"))
			{
				ImGui::Spacing();
				draw_tracker_settings();
				ImGui::EndTabItem();
			}

			// about tab
			if (ImGui::BeginTabItem("About"))
			{
				ImGui::Spacing();
				ImGui::Text(MOD_NAME " Plutonium Plugin " MOD_VERSION);
				ImGui::Text("Build date: " __DATE__);
				ImGui::Text("https://gitlab.com/EvelynYuki/t5-mod");
				ImGui::Separator();
				ImGui::EndTabItem();
			}

			ImGui::EndTabBar();
		}

		ImGui::End();
	}
}