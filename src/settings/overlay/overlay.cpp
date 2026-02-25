#include <std_include.hpp>

#include "handler.hpp"
#include "overlay.hpp"

#include "components/renderer.hpp"

#include <utils/string.hpp>
#include <utils/timer.hpp>

namespace overlay
{
	bool show_overlay = false;
	bool last_show_state = false;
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

		void toggle_overlay()
		{
			// have to be in a map
			if (!game::is_zombies_map())
			{
				show_warning = true;
				warning_timer.start();
				return;
			}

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

			// auto pause to prevent ending a game
			if (show_overlay && !game::is_paused())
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
					const std::type_info* previous_type = nullptr;
					bool previous_was_half = false;

					// draw settings individually
					for (const auto& setting : category->get_settings())
					{
						// if the dvar is null, skip over it
						// but only if the setting has a dvar attached to it
						if (setting->has_dvar() && !setting->get_dvar())
						{
#ifdef CT5_DEBUG
							plugin::get()->get_interface()->logging()->error(std::format(
								"setting '{}' has invalid dvar!",
								setting->get_name()
							));
#endif
							continue;
						}

						// makes stuff like checkboxes side by side, meant to help condense menu real estate
						const auto layout = setting->get_layout();
						const std::type_info& current_type = typeid(*setting);

						// only pair if the previous type is the same
						const auto type_matches = previous_type && (*previous_type == current_type);
						const auto is_half = layout == settings::layout_type::HALF;
						const auto can_pair = is_half && previous_was_half && type_matches;

						if (is_half)
						{
							if (!can_pair)
							{
								// close previous table if open
								if (table_open)
								{
									ImGui::EndTable();
									table_open = false;
								}

								// make a mini table out of the two settings
								const auto table_flags = ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoSavedSettings;
								if (ImGui::BeginTable("##SettingPairTable", 2, table_flags))
								{
									table_open = true;
									ImGui::TableNextColumn();
									setting->draw_ui_component();
								}

								previous_was_half = true;
								previous_type = &current_type;
							}
							else
							{
								// second item of same type pair
								ImGui::TableNextColumn();
								setting->draw_ui_component();

								// force next one to start new row
								previous_was_half = false;
								previous_type = nullptr;
							}
						}
						else
						{
							// end the table
							if (table_open)
							{
								ImGui::EndTable();
								table_open = false;
							}

							setting->draw_ui_component();
							previous_was_half = false;
							previous_type = nullptr;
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

		// opening menu via F9 key
		plugin::get()->get_interface()->scheduler()->every(
			check_toggle_key,
			25,
			scheduler::thread::game
		);

		renderer::add(draw_warning);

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
