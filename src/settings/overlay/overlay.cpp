#include <std_include.hpp>

#include "handler.hpp"
#include "overlay.hpp"
#include "settings/settings.hpp"

#include <utils/string.hpp>

namespace overlay
{
	bool show_overlay = false;
	bool set_overlay_pos = false;
	bool key_pressed = false;
	bool last_show_state = false;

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

		void toggle_overlay()
		{
			// toggle overlay rendering
			show_overlay = !show_overlay;

			// when enabling the overlay, make the game not want the mouse
			if (show_overlay)
			{
				ImGui::GetIO().MouseDrawCursor = true;
			}
			else
			{
				ImGui::GetIO().MouseDrawCursor = false;
				set_overlay_pos = false;
			}

			// auto pause the game to prevent ending a game
			const auto is_frontend = game::get_dvar_string("mapname") == "frontend";
			if (show_overlay && !game::is_paused() && !is_frontend)
			{
				game::Cbuf_AddText(0, "pause");
			}
		}

		scheduler::evaluation check_toggle_key()
		{
			// prevent toggling overlay too early
			if (!overlay::handler::initialized)
			{
				return scheduler::reschedule;
			}

			// are we closing? write to the config then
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

			return scheduler::reschedule;
		}

		scheduler::evaluation init_safe()
		{
			if (game::Dvar_GetInt("introscreen") == 0)
			{
				return scheduler::evaluation::reschedule;
			}

			MH_Initialize();
			overlay::handler::init();
			MH_EnableHook(MH_ALL_HOOKS);

			return scheduler::evaluation::remove;
		}
	}

	void draw_overlay()
	{
		const int window_width = *game::WindowWidth;
		const int window_height = *game::WindowHeight;

		// calculate size relative to the window
		constexpr float size = 0.75f;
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
		if (!set_overlay_pos)
		{
			ImGui::SetNextWindowPos(center_pos, ImGuiCond_Always);
			set_overlay_pos = true;
		}

		// set custom colors
		set_style();

		// title bar
		constexpr ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
		ImGui::Begin("Competitive T5 Overlay", &show_overlay, window_flags);

		if (ImGui::BeginTabBar("MainTabs", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton))
		{
			const auto categories = settings::get_categories();

			// add each category
			for (const auto& category : categories)
			{
				const auto& name = category->get_name();
				if (ImGui::BeginTabItem(name.c_str()))
				{
					ImGui::Spacing();

					// draw settings individually
					for (const auto& setting : category->get_settings())
					{
						// if the dvar is null, skip over it
						if (!setting->get_dvar())
						{
							continue;
						}

						ImGui::Spacing();
						setting->render();

						// do the description after rendering, but only if we have one
						const auto& description = setting->get_description();
						if (!description.empty() && ImGui::IsItemHovered())
						{
							ImGui::SetTooltip(description.c_str());
						}
					}

					ImGui::EndTabItem();
				}
			}

			ImGui::EndTabBar();
		}

		// closed from title close button
		// give the game control back
		if (!show_overlay)
		{
			set_overlay_pos = false;
		}

		ImGui::End();
	}

	void init()
	{
		// wait til the main menu loads
		// should give vanilla/plutonium time to setup
		plugin::pluto()->scheduler()->every(
			init_safe,
			25,
			scheduler::thread::game
		);

		// opening menu via F9 key
		plugin::pluto()->scheduler()->every(
			check_toggle_key,
			25,
			scheduler::thread::game
		);

		// in-game console command
		Cmd_AddCommand(ct5, toggle_overlay);
	}

	void shutdown()
	{
		// call config save
	}
}
