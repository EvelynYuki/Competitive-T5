#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "box_tracker.hpp"
#include "sound_monitor.hpp"

#include "components/scheduler.hpp"
#include <utils/string.hpp>

namespace box_tracker
{
	int box_hits = 0; // total box hits
	int current_box_hits = 0; // hits on the current box
	bool track_averages = false; // "finish setup" in furret's tracker
	bool show_averages = true;

	std::unordered_set<int> displaying_averages;
	std::unordered_map<int, WeaponAverageInfo_s> weapon_averages;
	std::vector<WeaponInfo_s> map_weapons;

	PlayerInventory_s current_inventory;
	PlayerInventory_s pre_box_inventory;

	namespace
	{
		bool is_displaying(WeaponInfo_s weapon_info)
		{
			return displaying_averages.contains(weapon_info.id);
		}

		template <typename T>
		bool vector_contains(std::vector<T> vec, T value)
		{
			return std::find(vec.begin(), vec.end(), value) != vec.end();
		}

		void draw_bt_text(const char* text, game::Font_s* font, float x, float y, float scale)
		{
			if (!font)
			{
				return;
			}

			float r = static_cast<float>(game::GetDvarFloat("cg_boxTrackerColorR"));
			float g = static_cast<float>(game::GetDvarFloat("cg_boxTrackerColorG"));
			float b = static_cast<float>(game::GetDvarFloat("cg_boxTrackerColorB"));
			float color[4] = { r, g, b, 1.0f };

			bool shadow = game::GetDvarInt("cg_boxTrackerShadow") == 1;
			float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.5f };
			float shadow_offset = 1.7f;

			if (shadow)
			{
				game::R_AddCmdDrawText(
					text,
					std::numeric_limits<int>::max(),
					font,
					x + shadow_offset,
					y + shadow_offset,
					scale,
					scale,
					0.0,
					shadow_color,
					0
				);
			}

			game::R_AddCmdDrawText(
				text,
				std::numeric_limits<int>::max(),
				font,
				x,
				y,
				scale,
				scale,
				0.0,
				color,
				0
			);
		}

		void draw_box_tracker()
		{
			if (game::GetDvarInt("cg_drawBoxTracker") == 0)
			{
				return;
			}

			game::dvar_s* dvar_x = game::GetDvar("cg_boxTrackerX");
			game::dvar_s* dvar_y = game::GetDvar("cg_boxTrackerY");
			game::dvar_s* dvar_scale = game::GetDvar("cg_boxTrackerScale");

			if (!dvar_x || !dvar_y || !dvar_scale)
			{
				return;
			}

			game::Font_s* font = game::get_optional_font("cg_boxTrackerFont");
			if (!font)
			{
				return;
			}

			// get the position
			float scale = dvar_scale->current.value;
			float small_scale = 0.80f * scale;
			float x = static_cast<float>(dvar_x->current.integer);
			float y = static_cast<float>(dvar_y->current.integer);
			float line_height = static_cast<float>(game::R_TextHeight(font));

			// these fonts are so big that they need this
			if (font == game::fonts::extraBigFont || font == game::fonts::bigFont)
			{
				line_height -= 5.0f;
			}

			// total box hits
			std::string box_hits_str = "Box Hits: " + std::to_string(box_hits);
			draw_bt_text(box_hits_str.c_str(), font, x, y, scale);
			y += line_height * scale;

			if (font != game::fonts::bigDevFont && font != game::fonts::smallDevFont)
			{
				y -= 15.0f;
			}

			// increase x for smaller strings
			x += 10.0f * scale;

			// hits on the current box
			if (game::GetDvarInt("cg_drawCurrentHits") == 1)
			{
				std::string current_hits_str = "Current: " + std::to_string(current_box_hits);
				draw_bt_text(current_hits_str.c_str(), font, x, y, small_scale);
				y += line_height * scale;
			}

			// weapon averages
			if (!show_averages)
			{
				return;
			}

			std::vector<WeaponInfo_s> weapons = map_weapons;

			for (int weapon_id : displaying_averages)
			{
				// Find weapon info
				auto it = std::find_if(map_weapons.begin(), map_weapons.end(), [weapon_id](const WeaponInfo_s& weapon_info) {
					return weapon_info.id == weapon_id;
				});

				if (it == map_weapons.end())
				{
					continue;
				}

				const WeaponInfo_s& weapon_info = *it;
				const char* weapon_name = weapon_info.name;

				if (!weapon_name)
				{
					continue;
				}

				const auto& stats = weapon_averages[weapon_id];

				float divider = stats.times_gotten > 0 ? static_cast<float>(stats.times_gotten) : 1.0f;
				float average = static_cast<float>(stats.hits) / divider;

				char buffer[256];
				std::snprintf(buffer, sizeof(buffer), "%s avg: %.2f", weapon_name, average);
				draw_bt_text(buffer, font, x, y, small_scale);
				y += line_height * scale;
			}
		}

		bool has_weapon(PlayerInventory_s inventory, int weapon_id)
		{
			return inventory.slot1 == weapon_id ||
				inventory.slot2 == weapon_id ||
				inventory.slot3 == weapon_id ||
				inventory.slot4 == weapon_id ||
				inventory.slot5 == weapon_id ||
				inventory.slot6 == weapon_id ||
				inventory.slot7 == weapon_id ||
				inventory.slot8 == weapon_id ||
				inventory.slot9 == weapon_id;
		}

		std::vector<int> get_changed_slots(PlayerInventory_s prev, PlayerInventory_s curr)
		{
			std::vector<int> changed = {};

			if (prev.slot1 != curr.slot1 && curr.slot1 != 0)
			{
				changed.push_back(curr.slot1);
			}

			if (prev.slot2 != curr.slot2 && curr.slot2 != 0)
			{
				changed.push_back(curr.slot2);
			}

			if (prev.slot3 != curr.slot3 && curr.slot3 != 0)
			{
				changed.push_back(curr.slot3);
			}

			if (prev.slot4 != curr.slot4 && curr.slot4 != 0)
			{
				changed.push_back(curr.slot4);
			}

			if (prev.slot5 != curr.slot5 && curr.slot5 != 0)
			{
				changed.push_back(curr.slot5);
			}

			if (prev.slot6 != curr.slot6 && curr.slot6 != 0)
			{
				changed.push_back(curr.slot6);
			}

			if (prev.slot7 != curr.slot7 && curr.slot7 != 0)
			{
				changed.push_back(curr.slot7);
			}

			if (prev.slot8 != curr.slot8 && curr.slot8 != 0)
			{
				changed.push_back(curr.slot8);
			}

			if (prev.slot9 != curr.slot9 && curr.slot9 != 0)
			{
				changed.push_back(curr.slot9);
			}

			return changed;
		}

		void add_hit_to_weapons(PlayerInventory_s inventory)
		{
			std::vector<WeaponInfo_s> weapons = map_weapons;

			for (const WeaponInfo_s& weapon_info : weapons)
			{
				int weapon_id = weapon_info.id;
				int papped_weapon_id = weapon_info.papped_id;
				const char* weapon_name = weapon_info.name;

				// only increment if the player does not have any variation of the weapon
				if (
					!has_weapon(inventory, weapon_id) &&
					!has_weapon(inventory, papped_weapon_id)
					)
				{
					weapon_averages[weapon_id].hits++;
				}
			}
		}

		void box_lid_changed(bool closing)
		{
			if (closing)
			{
				if (!track_averages)
				{
					return;
				}

				// compare player inventories for changes
				auto slot_changes = get_changed_slots(pre_box_inventory, current_inventory);

				// weapon picked up
				if (!slot_changes.empty())
				{
					std::vector<WeaponInfo_s> weapons = map_weapons;

					for (const WeaponInfo_s& weapon_info : weapons)
					{
						int weapon_id = weapon_info.id;
						const char* weapon_name = weapon_info.name;

						if (vector_contains(slot_changes, weapon_id))
						{
							weapon_averages[weapon_id].times_gotten++;
						}
					}
				}
			}
			else
			{
				// update hits
				box_hits++;
				current_box_hits++;

				// box was hit so we need to increment each weapon's total hits
				if (track_averages)
				{
					add_hit_to_weapons(current_inventory);

					// add hit to teddy bears
					weapon_averages[TEDDY_BEAR_ID].hits++;
				}
			}
		}

		void get_current_inventory()
		{
			current_inventory = {
				*game::WhitePlayerWeaponSlot1,
				*game::WhitePlayerWeaponSlot2,
				*game::WhitePlayerWeaponSlot3,
				*game::WhitePlayerWeaponSlot4,
				*game::WhitePlayerWeaponSlot5,
				*game::WhitePlayerWeaponSlot6,
				*game::WhitePlayerWeaponSlot7,
				*game::WhitePlayerWeaponSlot8,
				*game::WhitePlayerWeaponSlot9
			};
		}

		void reset()
		{
			weapon_averages.clear();
			box_hits = 0;
			current_box_hits = 0;

			// set the teddy bear stats
			weapon_averages[TEDDY_BEAR_ID].hits = 0;
			weapon_averages[TEDDY_BEAR_ID].times_gotten = 0;
		}
	}

	// the imgui options
	void draw_display_options()
	{
		// show averages?
		//ImGui::Checkbox("Show Averages", &show_averages);

		if (!show_averages)
		{
			return;
		}

		// todo: 5 total drop down options of every weapon
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// init stats
			reset();

			// drawing
			scheduler::loop(draw_box_tracker, scheduler::renderer);

			// box hit
			sound_monitor::add_listener("zmb_music_box", []()
			{
				// save inventories snapshot for comparison when the lid closes
				get_current_inventory();
				pre_box_inventory = current_inventory;
				box_lid_changed(false);
			});

			// box closed
			sound_monitor::add_listener("zmb_lid_close", []()
			{
				get_current_inventory();
				box_lid_changed(true);
			});

			sound_monitor::add_listener("zmb_laugh_child", []()
			{
				if (current_box_hits > 0)
				{
					current_box_hits = 0;
					weapon_averages[TEDDY_BEAR_ID].times_gotten++;
					// update the teddy bear average
				}
			});
		}

		void level_restart() override
		{
			reset();
		}

		void level_load(const char* map_name) override
		{
			if (!std::strcmp(map_name, "zombie_theater"))
			{
				map_weapons = theater_weapons;
				displaying_averages = { 72 };
			}
			else if (!std::strcmp(map_name, "zombie_pentagon"))
			{
				map_weapons = pentagon_weapons;
				displaying_averages = { 67, 69, 62 };
			}
			else if (!std::strcmp(map_name, "zombie_cosmodrome"))
			{
				map_weapons = cosmodrome_weapons;
				displaying_averages = { 69, 65 };
			}
			else if (!std::strcmp(map_name, "zombie_coast"))
			{
				map_weapons = coast_weapons;
				displaying_averages = { 72, 74, 68, 64, 70 };
			}
			else if (!std::strcmp(map_name, "zombie_temple"))
			{
				map_weapons = temple_weapons;
				displaying_averages = { 69 };
			}
			else if (!std::strcmp(map_name, "zombie_moon"))
			{
				map_weapons = moon_weapons;
				displaying_averages = { 78, 73, 76 };
			}
			else if (!std::strcmp(map_name, "zombie_cod5_prototype"))
			{
				map_weapons = prototype_weapons;
				displaying_averages = { 37 };
			}
			else if (!std::strcmp(map_name, "zombie_cod5_asylum"))
			{
				map_weapons = asylum_weapons;
				displaying_averages = { 37 };
			}
			else if (!std::strcmp(map_name, "zombie_cod5_sumpf"))
			{
				map_weapons = sumpf_weapons;
				displaying_averages = { 25, 39, 22 };
			}
			else if (!std::strcmp(map_name, "zombie_cod5_factory"))
			{
				map_weapons = factory_weapons;
				displaying_averages = { 78 };
			}
			else
			{
				// probably campaign mission or something
				map_weapons = {};
				displaying_averages = {};
			}
		}
	};
}
REGISTER_COMPONENT(box_tracker::component)