#include <std_include.hpp>

#include "options.hpp"
#include "dvars.hpp"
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
			constexpr float alpha = 1.00f;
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
			colors[ImGuiCol_Border] = ImVec4(0, 0, 0, 0);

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
			//style.WindowRounding = rounding;
			style.FrameRounding = rounding;
			style.GrabRounding = rounding;
			style.TabRounding = rounding;
			style.ScrollbarRounding = rounding;
		}

		void dvar_float_slider(
			const char* label,
			std::string id,
			game::dvar_s* dvar,
			float min,
			float max,
			float step = 0.5f,
			float step_fast = 1.0f
		)
		{
			if (!dvar)
			{
				return;
			}

			// update the bounds
			dvar->limits.value.max = max;
			dvar->limits.value.min = min;

			float value = dvar->current.value;
			const float original = value;

			// label
			ImGui::Text("%s", label);

			// slider
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			std::string slider_id = "##" + id + "_slider";
			bool changed = ImGui::SliderFloat(slider_id.c_str(), &value, min, max, "%.1f");
			ImGui::PopItemWidth();

			// manual input
			ImGui::SameLine();
			ImGui::PushItemWidth(COMPONENT_WIDTH);
			std::string input_id = "##" + id + "_input";
			changed |= ImGui::InputFloat(input_id.c_str(), &value, step, step_fast, "%.1f");
			ImGui::PopItemWidth();

			if (changed && value != original)
			{
				value = std::clamp(value, min, max);
				dvar->current.value = value;
			}
		}

		void dvar_combo(
			const char* label,
			std::string id,
			game::dvar_s* dvar,
			const char* options[],
			const int count
		)
		{
			const int current_value = dvar->current.integer;
			int index = 0;

			// get the index of the current value
			for (int i = 0; i < count; i++)
			{
				if (current_value == i)
				{
					index = i;
					break;
				}
			}

			const int original = index;
			ImGui::Text("%s", label);
			ImGui::PushItemWidth(COMPONENT_WIDTH);

			std::string combo_id = "##" + id + "_combo";
			if (ImGui::Combo(combo_id.c_str(), &index, options, count) && index != original)
			{
				dvar->current.integer = index;
			}

			ImGui::PopItemWidth();
		}

		void draw_general_settings()
		{
			// fixed backspeed toggle
			bool fixed_backspeed = dvars::cg_fixedBackspeed->current.enabled;
			if (ImGui::Checkbox("Fixed Backspeed", &fixed_backspeed))
			{
				dvars::cg_fixedBackspeed->current.enabled = fixed_backspeed;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_fixedBackspeed->description);
			}

			// knife lunge toggle
			bool knife_lunge = dvars::cg_enableKnifeLunge->current.enabled;
			if (ImGui::Checkbox("Enable Knife Lunge", &knife_lunge))
			{
				dvars::cg_enableKnifeLunge->current.enabled = knife_lunge;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Toggle if you should lunge when knifing.");
			}

			// mule kick toggle
			bool mule_kick = dvars::cg_enableMuleKick->current.enabled;
			if (ImGui::Checkbox("Enable Mule Kick", &mule_kick))
			{
				dvars::cg_enableMuleKick->current.enabled = mule_kick;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_enableMuleKick->description);
			}

			// always dempsey toggle
			bool always_first_char = dvars::cg_alwaysFirstCharacter->current.enabled;
			if (ImGui::Checkbox("Always First Character", &always_first_char))
			{
				dvars::cg_alwaysFirstCharacter->current.enabled = always_first_char;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_alwaysFirstCharacter->description);
			}

			// menu blur toggle
			bool draw_menu_blur = dvars::cg_drawMenuBlur->current.enabled;
			if (ImGui::Checkbox("Draw Menu Blur", &draw_menu_blur))
			{
				dvars::cg_drawMenuBlur->current.enabled = draw_menu_blur;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_drawMenuBlur->description);
			}

			// borderless window toggle
			bool r_noborder = game::Dvar_GetBool("r_noborder");
			if (ImGui::Checkbox("No Border", &r_noborder))
			{
				game::Dvar_SetBoolByName("r_noborder", r_noborder);

				// if they're going borderless, adjust the window pos dvars
				if (r_noborder)
				{
					game::dvar_s* vid_xpos = game::Dvar_FindVar("vid_xpos");
					game::dvar_s* vid_ypos = game::Dvar_FindVar("vid_ypos");

					if (vid_xpos && vid_ypos)
					{
						vid_xpos->current.integer = 0;
						vid_ypos->current.integer = 0;
					}
				}
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(
					"Remove the window border (borderless).\n"
					"NOTE: Requires a game restart to take effect!"
				);
			}

			// fov
			ImGui::Spacing();
			dvar_float_slider(
				"Field of View",
				"cg_fov_slider",
				game::cg_fov,
				65.0f,
				120.0f,
				1.0f
			);

			// view model fov
			dvar_float_slider(
				"View Model Field of View",
				"cg_fov_default_slider",
				game::cg_fov_default,
				65.0f,
				90.0f,
				1.0f
			);

			// black screen fix
			ImGui::Spacing();
			if (ImGui::Button("FIX 25D BLACK SCREEN##fix_black_screen", ImVec2(180, 0)))
			{
				game::Cbuf_AddText(0, "fade 0 0 0 0 0");
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(
					"As of September 2025, we have discovered that the 25 day black screen\n"
					"bug is the map fade-in being overlayed on top of the game.\n\n"
					"This button runs a command that exists in vanilla to fix it:\n"
					"\"fade 0 0 0 0 0\""
				);
			}

			// allow them to mute certain sounds
			ImGui::Spacing();
			ImGui::SeparatorText("Sound Settings");

			// mute character voices
			bool mute_characters = dvars::cg_muteCharacters->current.enabled;
			if (ImGui::Checkbox("Mute Characters", &mute_characters))
			{
				dvars::cg_muteCharacters->current.enabled = mute_characters;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_muteCharacters->description);
			}

			// mute zombie screams
			bool mute_zombies = dvars::cg_muteZombies->current.enabled;
			if (ImGui::Checkbox("Mute Zombies", &mute_zombies))
			{
				dvars::cg_muteZombies->current.enabled = mute_zombies;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_muteZombies->description);
			}

			// mute excavator alarms
			bool mute_exca_alarms = dvars::cg_muteExcavatorAlarms->current.enabled;
			if (ImGui::Checkbox("Mute Excavator Alarms", &mute_exca_alarms))
			{
				dvars::cg_muteExcavatorAlarms->current.enabled = mute_exca_alarms;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_muteExcavatorAlarms->description);
			}

			// sound fix
			ImGui::Spacing();
			if (ImGui::Button("FIX BROKEN SOUND##fix_broken_sound", ImVec2(160, 0)))
			{
				game::Cbuf_AddText(0, "snd_restart_soft");
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(
					"When your audio device disconnects from your system, you will lose audio from the game.\n"
					"You can use this button to fix that."
				);
			}

			// safe area stuff from pluto
			ImGui::Spacing();
			ImGui::SeparatorText("Safe Area Settings");

			dvar_float_slider(
				"Horizontal Offset",
				"safe_area_h",
				game::Dvar_FindVar("safearea_adjusted_horizontal"),
				0.0f,
				1.0f,
				0.05f,
				0.10f
			);

			ImGui::Spacing();

			dvar_float_slider(
				"Vertical Offset",
				"safe_area_v",
				game::Dvar_FindVar("safearea_adjusted_vertical"),
				0.0f,
				1.0f,
				0.05f,
				0.10f
			);

			ImGui::Spacing();
			if (ImGui::Button("APPLY##apply_safe_area", ImVec2(120, 0)))
			{
				game::Cbuf_AddText(0, "vid_restart");
			}
		}

		void draw_game_timer_settings()
		{
			// timer toggle
			bool draw_timer = dvars::cg_drawGameTimer->current.enabled;
			if (ImGui::Checkbox(
				"Enabled##game_timer_enabled",
				&draw_timer
			))
			{
				dvars::cg_drawGameTimer->current.enabled = draw_timer;
			}

			if (!draw_timer)
			{
				return;
			}

			// milliseconds
			bool draw_ms = dvars::cg_drawGameTimerMS->current.enabled;
			if (ImGui::Checkbox(
				"Show Milliseconds##game_timer_ms",
				&draw_ms
			))
			{
				dvars::cg_drawGameTimerMS->current.enabled = draw_ms;
			}

			// shadow
			bool draw_shadow = dvars::cg_gameTimerShadow->current.enabled;
			if (ImGui::Checkbox(
				"Text Shadow##game_timer_shadow",
				&draw_shadow
			))
			{
				dvars::cg_gameTimerShadow->current.enabled = draw_shadow;
			}

			// font
			const char* fonts[] =
			{
				"Large Debug", // 0
				"Small Debug", // 1
				"Extra Large", // 2
				"Large", // 3
				"Bold", // 4
				"Normal", // 5 
				"Small" // 6
			};
			dvar_combo(
				"Font",
				"game_timer_font",
				dvars::cg_gameTimerFont,
				fonts,
				IM_ARRAYSIZE(fonts)
			);

			// anchor
			const char* anchors[] = { "Left", "Right", "Center" };
			dvar_combo(
				"Anchor",
				"game_timer_anchor",
				dvars::cg_gameTimerAnchor,
				anchors,
				IM_ARRAYSIZE(anchors)
			);

			// scale
			dvar_float_slider(
				"Scale",
				"game_timer_scale",
				dvars::cg_gameTimerScale, 
				0.5f,
				2.0f,
				0.1f,
				0.5f
			);

			// x
			dvar_float_slider(
				"X Position",
				"game_timer_x",
				dvars::cg_gameTimerX,
				0.0f,
				static_cast<float>(*game::WindowWidth)
			);

			// y
			dvar_float_slider(
				"Y Position",
				"game_timer_y",
				dvars::cg_gameTimerY,
				0.0f,
				static_cast<float>(*game::WindowHeight)
			);

			// color
			ImGui::Spacing();
			ImGui::Text("Color");

			static float color[3] = {
				dvars::cg_gameTimerColorR->current.value,
				dvars::cg_gameTimerColorG->current.value,
				dvars::cg_gameTimerColorB->current.value
			};
			if (ImGui::ColorEdit3("##game_timer_color", color))
			{
				dvars::cg_gameTimerColorR->current.value = color[0];
				dvars::cg_gameTimerColorG->current.value = color[1];
				dvars::cg_gameTimerColorB->current.value = color[2];
			}
		}

		void draw_round_timer_settings()
		{
			// timer toggle
			bool draw_timer = dvars::cg_drawRoundTimer->current.enabled;
			if (ImGui::Checkbox(
				"Enabled##round_timer_enabled",
				&draw_timer
			))
			{
				dvars::cg_drawRoundTimer->current.enabled = draw_timer;
			}

			if (!draw_timer)
			{
				return;
			}

			// milliseconds
			bool draw_ms = dvars::cg_drawRoundTimerMS->current.enabled;
			if (ImGui::Checkbox(
				"Show Milliseconds##draw_round_timer_ms",
				&draw_ms
			))
			{
				dvars::cg_drawRoundTimerMS->current.enabled = draw_ms;
			}

			// shadow
			bool draw_shadow = dvars::cg_roundTimerShadow->current.enabled;
			if (ImGui::Checkbox(
				"Text Shadow##round_timer_shadow",
				&draw_shadow
			))
			{
				dvars::cg_roundTimerShadow->current.enabled = draw_shadow;
			}

			// pause at end of rounds
			bool pause = dvars::cg_pauseRoundTimer->current.enabled;
			if (ImGui::Checkbox(
				"Pause on Round End##round_timer_pause",
				&pause
			))
			{
				dvars::cg_pauseRoundTimer->current.enabled = pause;
			}

			// font
			const char* fonts[] =
			{
				"Large Debug", // 0
				"Small Debug", // 1
				"Extra Large", // 2
				"Large", // 3
				"Bold", // 4
				"Normal", // 5 
				"Small" // 6
			};
			dvar_combo(
				"Font",
				"round_timer_font",
				dvars::cg_roundTimerFont,
				fonts,
				IM_ARRAYSIZE(fonts)
			);

			// anchor
			const char* anchors[] = { "Left", "Right", "Center" };
			dvar_combo(
				"Anchor",
				"round_timer_anchor",
				dvars::cg_roundTimerAnchor,
				anchors,
				IM_ARRAYSIZE(anchors)
			);

			// scale
			dvar_float_slider(
				"Scale",
				"round_timer_scale",
				dvars::cg_roundTimerScale,
				0.5f,
				2.0f,
				0.1f,
				0.5f
			);

			// x
			dvar_float_slider(
				"X Position",
				"round_timer_x",
				dvars::cg_roundTimerX,
				0.0f,
				static_cast<float>(*game::WindowWidth)
			);

			// y
			dvar_float_slider(
				"Y Position",
				"round_timer_y",
				dvars::cg_roundTimerY,
				0.0f,
				static_cast<float>(*game::WindowHeight)
			);

			// color
			ImGui::Spacing();
			ImGui::Text("Color");

			static float color[3] = {
				dvars::cg_roundTimerColorR->current.value,
				dvars::cg_roundTimerColorG->current.value,
				dvars::cg_roundTimerColorB->current.value
			};
			if (ImGui::ColorEdit3("##round_timer_color", color))
			{
				dvars::cg_roundTimerColorR->current.value = color[0];
				dvars::cg_roundTimerColorG->current.value = color[1];
				dvars::cg_roundTimerColorB->current.value = color[2];
			}
		}

		void draw_tracker_settings()
		{
			// allow labels to be inverted
			bool reverse_labels = dvars::cg_reverseLabels->current.enabled;
			if (ImGui::Checkbox("Reverse Labels", &reverse_labels))
			{
				dvars::cg_reverseLabels->current.enabled = reverse_labels;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_reverseLabels->description);
			}

			// vanilla fps counter
			bool draw_fps = game::cg_drawFPS->current.integer == 1;
			if (ImGui::Checkbox("In-Game FPS Counter", &draw_fps))
			{
				game::cg_drawFPS->current.integer = draw_fps ? 1 : 0;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(game::cg_drawFPS->description);
			}

			// black screen
			bool draw_black_screen = dvars::cg_drawBlackScreen->current.enabled;
			if (ImGui::Checkbox("Black Screen Tracker", &draw_black_screen))
			{
				dvars::cg_drawBlackScreen->current.enabled = draw_black_screen;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_drawBlackScreen->description);
			}

			// reset
			bool draw_reset = dvars::cg_drawReset->current.enabled;
			if (ImGui::Checkbox("Reset Tracker", &draw_reset))
			{
				dvars::cg_drawReset->current.enabled = draw_reset;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_drawReset->description);
			}

			// box error
			bool draw_box_error = dvars::cg_drawBoxError->current.enabled;
			if (ImGui::Checkbox("Box Error Tracker", &draw_box_error))
			{
				dvars::cg_drawBoxError->current.enabled = draw_box_error;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_drawBoxError->description);
			}

			// drops tracker
			bool draw_drops_grabbed = dvars::cg_drawDropsGrabbed->current.enabled;
			if (ImGui::Checkbox("Drops Grabbed Tracker", &draw_drops_grabbed))
			{
				dvars::cg_drawDropsGrabbed->current.enabled = draw_drops_grabbed;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_drawDropsGrabbed->description);
			}

			// g_spawn
			bool draw_gspawn = dvars::cg_drawGSpawn->current.enabled;
			if (ImGui::Checkbox("G_Spawn Tracker", &draw_gspawn))
			{
				dvars::cg_drawGSpawn->current.enabled = draw_gspawn;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_drawGSpawn->description);
			}

			// claymores counter
			bool draw_claymores = dvars::cg_drawClaymores->current.enabled;
			if (ImGui::Checkbox("Claymores Tracker", &draw_claymores))
			{
				dvars::cg_drawClaymores->current.enabled = draw_claymores;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_drawClaymores->description);
			}

			// velocity
			bool draw_velocity = dvars::cg_drawVelocity->current.enabled;
			if (ImGui::Checkbox("Velocity Tracker", &draw_velocity))
			{
				dvars::cg_drawVelocity->current.enabled = draw_velocity;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip(dvars::cg_drawVelocity->description);
			}
		}

#if PLUGIN_DEBUG >= 1
		void draw_debug_settings()
		{

		}
#endif
	}

	void render()
	{
		ImGui::SetNextWindowPos(ImGui::GetMainViewport()->Pos);
		ImGui::SetNextWindowSize(ImGui::GetMainViewport()->Size);
		ImGui::SetCursorPosX((ImGui::GetContentRegionAvail().x - COMPONENT_WIDTH) * 0.5f);

		// Set custom colors
		set_style();

		constexpr ImGuiWindowFlags window_flags =
			ImGuiWindowFlags_NoTitleBar |
			ImGuiWindowFlags_NoMove |
			ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoCollapse;

		ImGui::Begin("##t5m_overlay", nullptr, window_flags);

		if (ImGui::BeginTabBar("MainTabs", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton))
		{
			if (ImGui::BeginTabItem("General"))
			{
				ImGui::Spacing();
				draw_general_settings();
				ImGui::EndTabItem();
			}

			if (ImGui::BeginTabItem("Game Timer"))
			{
				ImGui::Spacing();
				draw_game_timer_settings();
				ImGui::EndTabItem();
			}

			if (ImGui::BeginTabItem("Round Timer"))
			{
				ImGui::Spacing();
				draw_round_timer_settings();
				ImGui::EndTabItem();
			}

			if (ImGui::BeginTabItem("Trackers"))
			{
				ImGui::Spacing();
				draw_tracker_settings();
				ImGui::EndTabItem();
			}

#if PLUGIN_DEBUG >= 1
			if (ImGui::BeginTabItem("Debug"))
			{
				ImGui::Spacing();
				draw_debug_settings();
				ImGui::EndTabItem();
			}
#endif

			if (ImGui::BeginTabItem("About"))
			{
				ImGui::Spacing();
				ImGui::Text(PLUGIN_NAME " Plugin " PLUGIN_VERSION);
				ImGui::Text("Build Date: " __DATE__);
				ImGui::TextLinkOpenURL(
					"https://gitlab.com/EvelynYuki/" PLUGIN_NAME,
					"https://gitlab.com/EvelynYuki/" PLUGIN_NAME
				);
				ImGui::Separator();
				ImGui::EndTabItem();
			}

			ImGui::EndTabBar();
		}

		ImGui::End();
	}
}