#include <std_include.hpp>

#ifndef CT5_LITE

#include "handler.hpp"
#include "overlay.hpp"

#include "components/renderer.hpp"
#include "components/threader.hpp"

#include <utils/string.hpp>
#include <utils/timer.hpp>

namespace overlay
{
	bool show_overlay = false;
	bool set_overlay_pos = false;
	bool key_pressed = false;

	static utils::timer::Timer warning_timer;
	bool show_warning = false;
	constexpr auto warning_time = 5s;

	namespace
	{
		void draw_warning()
		{
			const auto timer_up = warning_timer.elapsed() > warning_time;
			if (timer_up)
			{
				warning_timer.stop();
				warning_timer.reset();
				show_warning = false;
			}

			if (!show_warning)
			{
				return;
			}

			auto* font = game::rendering::bigFont;
			if (!font)
			{
				return;
			}

			constexpr auto* text = "To access CT5, you must be in a Zombies map.";
			constexpr auto scale = 1.0f;
			constexpr float color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
			game::rendering::text(text, font, 0.0f, -35.0f, scale, color, true, true);
		}

		void show_warning_text()
		{
			if (show_warning)
			{
				return;
			}

			show_warning = true;
			warning_timer.start();
		}

		void toggle_overlay()
		{
			if (!overlay::handler::initialized)
			{
				LOG_ERROR("[overlay::toggle_overlay] Not ready yet!");
				return;
			}

			// have to be in a zombies map
#ifndef DEBUG
			if (!game::in_zombies_map())
			{
				show_warning_text();
				LOG_ERROR("To access CT5, you must be in a Zombies map.");
				return;
			}
#endif

			show_overlay = !show_overlay;

			if (!show_overlay)
			{
				LOG_INFO("[overlay::toggle_overlay] Saving options to the config");
				set_overlay_pos = false;
				game::Cbuf_AddText(0, "writeconfig config.cfg");
			}

#ifndef DEBUG
			const auto pause = !game::is_paused();
#else
			const auto pause = !game::is_paused() && game::in_zombies_map();
#endif

			// auto pause to prevent ending a game
			if (show_overlay && pause)
			{
				game::Cbuf_AddText(0, "pause");
			}
		}

		scheduler::evaluation check_toggle_key()
		{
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
			const auto introscreen = game::Dvar_GetInt("introscreen");
			if (introscreen == 0)
			{
				return scheduler::evaluation::reschedule;
			}

			LOG_INFO("[overlay::init_safe] introscreen is {}, initializing", introscreen);
			MH_Initialize();
			overlay::handler::init();
			MH_EnableHook(MH_ALL_HOOKS);
			LOG_INFO("[overlay::init_safe] initialized");

			return scheduler::evaluation::remove;
		}
	}

	void draw_overlay()
	{
#ifndef DEBUG
		// if not paused, hide the overlay
		// this prevents some deadlock issues
		if (!game::is_paused())
		{
			show_overlay = false;
			set_overlay_pos = false;
			ImGui::GetIO().MouseDrawCursor = false;
			LOG_INFO("[overlay::draw_overlay] waiting for the game to pause");
			return;
		}
#endif

		const auto window_width = *game::WindowWidth;
		const auto window_height = *game::WindowHeight;

		// calculate size relative to the window
		constexpr auto size = 0.75f;
		const auto overlay_width = window_width * size;
		const auto overlay_height = window_height * size;

		// center position
		const auto center_pos = ImVec2(
			(window_width - overlay_width) * 0.5f,
			(window_height - overlay_height) * 0.5f
		);

		const ImVec2 overlay_size(overlay_width, overlay_height);
		ImGui::SetNextWindowSize(overlay_size, ImGuiCond_Always);

		// set position and size only once
		if (!set_overlay_pos)
		{
			ImGui::SetNextWindowPos(center_pos, ImGuiCond_Always);
			set_overlay_pos = true;
		}

		// title bar
		constexpr ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
		ImGui::Begin("Competitive T5 " GIT_REVISION_STR, &show_overlay, window_flags);

		if (ImGui::BeginTabBar("MainTabs", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton))
		{
			const auto categories = settings::get_categories();

			// add each category
			for (const auto& category : categories)
			{
				const auto& name = category->get_name();

				if (ImGui::BeginTabItem(name.c_str()))
				{
					bool table_open = false;

					// draw settings individually
					for (const auto& setting : category->get_settings())
					{
						// if the dvar is null, skip over it
						// but only if the setting has a dvar attached to it
						if (setting->has_dvar() && !setting->get_dvar())
						{
							LOG_ERROR("[overlay::draw_overlay] Setting '{}' has an invalid dvar!", setting->get_name());
							continue;
						}

						// makes stuff like checkboxes side by side, meant to help condense menu real estate
						const auto layout = setting->get_layout();
						if (layout == settings::layout_type::HALF)
						{
							if (!table_open)
							{
								const auto flags = ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoSavedSettings;
								if (ImGui::BeginTable( "##ToggleTable", 2, flags))
								{
									table_open = true;
								}
							}

							ImGui::TableNextColumn();

							ImGui::BeginGroup();
							setting->draw_ui_component();
							ImGui::EndGroup();
						}
						else
						{
							// end the table
							if (table_open)
							{
								ImGui::EndTable();
								table_open = false;
							}

							ImGui::BeginGroup();
							setting->draw_ui_component();
							ImGui::EndGroup();
						}

						// do the description after rendering, but only if we have one
						const auto& description = setting->get_description();
						if (!description.empty() && ImGui::IsItemHovered())
						{
							ImGui::SetTooltip(description.c_str());
						}
					}

					if (table_open)
					{
						ImGui::EndTable();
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
		plugin::get()->get_interface()->scheduler()->every(
			init_safe,
			25,
			scheduler::thread::game
		);

		renderer::add(draw_warning);
		threader::add(check_toggle_key); // F9 bind

		// in-game console command
		Cmd_AddCommand(ct5, toggle_overlay);
	}

	class component final : public component_interface
	{
	public:
		void on_game_shutdown() override
		{
			warning_timer.stop();
			warning_timer.reset();
			show_warning = false;
		}
	};
}

REGISTER_COMPONENT(overlay::component)

#endif
