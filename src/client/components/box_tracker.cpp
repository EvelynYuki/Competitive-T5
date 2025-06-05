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
	bool track_averages = true; // "finish setup" in furret's tracker

	PlayerInventory_s white_inventory;
	PlayerInventory_s blue_inventory;
	PlayerInventory_s yellow_inventory;
	PlayerInventory_s green_inventory;

	PlayerInventory_s pre_box_white_inventory;
	PlayerInventory_s pre_box_blue_inventory;
	PlayerInventory_s pre_box_yellow_inventory;
	PlayerInventory_s pre_box_green_inventory;

	namespace
	{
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
					(y * scale) + shadow_offset,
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
				y * scale,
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

			game::dvar_t* dvar_x = game::GetDvar("cg_boxTrackerX");
			game::dvar_t* dvar_y = game::GetDvar("cg_boxTrackerY");
			game::dvar_t* dvar_scale = game::GetDvar("cg_boxTrackerScale");

			float scale = dvar_scale->current.value;
			float current_hits_scale = 0.75f * scale;
			float x = static_cast<float>(dvar_x->current.integer);
			float y = static_cast<float>(dvar_y->current.integer);

			game::Font_s* font = game::get_optional_font("cg_boxTrackerFont");
			if (!font)
			{
				return;
			}

			// total box hits
			std::string box_hits_str = "Box Hits: " + std::to_string(box_hits);
			draw_bt_text(box_hits_str.c_str(), font, x, y, scale);

			// hits on the current box
			if (game::GetDvarInt("cg_drawCurrentHits") == 1)
			{
				std::string current_hits_str = "Current: " + std::to_string(box_hits);
				int y_offset = font != game::fonts::extraBigFont &&
					font != game::fonts::bigFont ? 10 : 0;
				y += (game::R_TextHeight(font) + 25 + y_offset);
				draw_bt_text(current_hits_str.c_str(), font, x, y, current_hits_scale);
			}

			float averages_x = x + 5;
			float averages_y = y + 15;

			// weapon averages, allow up to 5 to be displayed, since this will probably be massive and in the game
		}

		bool compare_inventories(PlayerInventory_s previous, PlayerInventory_s current)
		{
			return previous.slot1 != current.slot1 ||
				previous.slot2 != current.slot2 ||
				previous.slot3 != current.slot3 ||
				previous.slot4 != current.slot4 ||
				previous.slot5 != current.slot5 ||
				previous.slot6 != current.slot6 ||
				previous.slot7 != current.slot7 ||
				previous.slot8 != current.slot8 ||
				previous.slot9 != current.slot9;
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
				bool white_changed = compare_inventories(pre_box_white_inventory, white_inventory);
				bool blue_changed = compare_inventories(pre_box_blue_inventory, blue_inventory);
				bool yellow_changed = compare_inventories(pre_box_yellow_inventory, yellow_inventory);
				bool green_changed = compare_inventories(pre_box_green_inventory, green_inventory);

				if (white_changed || blue_changed || yellow_changed || green_changed)
				{
					// recalculate the weapon averages here

				}
			}
			else
			{
				// update hits
				box_hits++;
				current_box_hits++;
				
				if (track_averages)
				{
					// add 1 hit to each weapon then recalculate averages
				}
			}
		}

		void get_current_inventories()
		{
			white_inventory = {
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

			blue_inventory = {
				*game::BluePlayerWeaponSlot1,
				*game::BluePlayerWeaponSlot2,
				*game::BluePlayerWeaponSlot3,
				*game::BluePlayerWeaponSlot4,
				*game::BluePlayerWeaponSlot5,
				*game::BluePlayerWeaponSlot6,
				*game::BluePlayerWeaponSlot7,
				*game::BluePlayerWeaponSlot8,
				*game::BluePlayerWeaponSlot9,
			};

			yellow_inventory = {
				*game::YellowPlayerWeaponSlot1,
				*game::YellowPlayerWeaponSlot2,
				*game::YellowPlayerWeaponSlot3,
				*game::YellowPlayerWeaponSlot4,
				*game::YellowPlayerWeaponSlot5,
				*game::YellowPlayerWeaponSlot6,
				*game::YellowPlayerWeaponSlot7,
				*game::YellowPlayerWeaponSlot8,
				*game::YellowPlayerWeaponSlot9,
			};

			green_inventory = {
				*game::GreenPlayerWeaponSlot1,
				*game::GreenPlayerWeaponSlot2,
				*game::GreenPlayerWeaponSlot3,
				*game::GreenPlayerWeaponSlot4,
				*game::GreenPlayerWeaponSlot5,
				*game::GreenPlayerWeaponSlot6,
				*game::GreenPlayerWeaponSlot7,
				*game::GreenPlayerWeaponSlot8,
				*game::GreenPlayerWeaponSlot9,
			};
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// drawing
			scheduler::loop(draw_box_tracker, scheduler::renderer);

			// box hit
			sound_monitor::add_listener("zmb_music_box", []()
			{
				// save inventories snapshot for comparison when the lid closes
				get_current_inventories();
				
				pre_box_white_inventory = white_inventory;
				pre_box_blue_inventory = blue_inventory;
				pre_box_yellow_inventory = yellow_inventory;
				pre_box_green_inventory = green_inventory;

				box_lid_changed(false);
			});

			// box closed
			sound_monitor::add_listener("zmb_lid_close", []()
			{
				get_current_inventories();
				box_lid_changed(true);
			});

			sound_monitor::add_listener("zmb_box_poof", []()
			{
				if (current_box_hits > 0)
				{
					current_box_hits = 0;
					game::Com_Printf(1, "Box is moving.\n");
					// add to the teddy bear average
				}
			});
		}
	};
}
REGISTER_COMPONENT(box_tracker::component)