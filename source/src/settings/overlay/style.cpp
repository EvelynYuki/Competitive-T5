#include <std_include.hpp>

#ifndef CT5_LITE

#include "style.hpp"
#include "font.hpp"

namespace overlay::style
{
	namespace
	{
		void configure_io(ImGuiIO& io)
		{
			io.IniFilename = nullptr;
			io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
		}

		void load_fonts(ImGuiIO& io)
		{
			io.Fonts->Clear();
			io.Fonts->AddFontFromMemoryCompressedBase85TTF(
				roboto_medium_compressed_data_base85,
				20.0f
			);
		}

		void apply_colors(ImGuiStyle& style)
		{
			constexpr auto alpha = 0.80f;
			const ImVec4 bg_dark = { 0.05f, 0.05f, 0.05f, alpha };
			const ImVec4 bg_medium = { 0.15f, 0.15f, 0.15f, alpha };
			const ImVec4 bg_light = { 0.25f, 0.25f, 0.25f, alpha };
			const ImVec4 accent = { 0.30f, 0.30f, 0.30f, alpha };
			const ImVec4 white = { 1.00f, 1.00f, 1.00f, alpha };
			const ImVec4 mid_white = { 0.55f, 0.55f, 0.55f, alpha };
			const ImVec4 semi_white = { 0.85f, 0.85f, 0.85f, alpha };
			const ImVec4 bg_darker = { 0.05f, 0.05f, 0.05f, alpha };

			auto& colors = style.Colors;

			// windows
			colors[ImGuiCol_WindowBg] = bg_dark;
			colors[ImGuiCol_ChildBg] = bg_dark;
			colors[ImGuiCol_PopupBg] = bg_dark;
			colors[ImGuiCol_Border] = bg_light;
			colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.35f);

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
			colors[ImGuiCol_CheckMark] = white;
			colors[ImGuiCol_SliderGrab] = mid_white;
			colors[ImGuiCol_SliderGrabActive] = semi_white;

		}

		void apply_rounding(ImGuiStyle& style)
		{
			constexpr auto rounding = 3.0f;
			style.WindowRounding = rounding;
			style.FrameRounding = rounding;
			style.GrabRounding = rounding;
			style.TabRounding = rounding;
			style.ScrollbarRounding = rounding;
		}

		void apply_scaling(ImGuiStyle& style)
		{
			const auto cursor_scale = style.MouseCursorScale;
			style.ScaleAllSizes(1.75f);
			style.MouseCursorScale = cursor_scale; // reset it back, cursor is affected by ScaleAllSizes
		}
	}

	void apply()
	{
		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle& style = ImGui::GetStyle();

		configure_io(io);
		load_fonts(io);
		apply_colors(style);
		apply_rounding(style);
		apply_scaling(style);
	}
}

#endif
