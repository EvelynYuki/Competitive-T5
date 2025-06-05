#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "box_tracker.hpp"
#include "sound_monitor.hpp"
#include <utils/string.hpp>

namespace box_tracker
{
	int box_hits = 0;
	bool track_averages = false;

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

		void draw_box_tracker()
		{
			// box hits, example: "Box Hits : 1000"

			// weapon averages, allow up to 5 to be displayed, since this will probably be massive and in the game
		}

		void box_lid_changed(bool closing)
		{
			if (closing)
			{
				if (track_averages)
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
				
				if (track_averages)
				{
					// increase weapon averages by 1 box hit, recalculate averages current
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
		}
	};
}
REGISTER_COMPONENT(box_tracker::component)