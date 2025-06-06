#pragma once

namespace box_tracker
{
	struct PlayerInventory_s
	{
		int slot1 = 0;
		int slot2 = 0;
		int slot3 = 0;
		int slot4 = 0;
		int slot5 = 0;
		int slot6 = 0;
		int slot7 = 0;
		int slot8 = 0;
		int slot9 = 0;
	};

	struct WeaponInfo_s
	{
		int id;
		int papped_id;
		const char* name;
	};

	struct WeaponAverageInfo_s
	{
		int hits = 0;
		int times_gotten = 0;
	};

	// for some reason the weapon ids are different on each map
	// todo: use the player states so we can go based off of actual weapon names
	std::vector<WeaponInfo_s> cotd_weapons = {
        { 8, 9, "Python" },
        { 10, 11, "CZ75" },
        { 17, 18, "G11" },
        { 19, 20, "FAMAS" },
        { 30, 31, "Spectre" },
        { 35, 37, "CZ75x2" },
        { 42, 43, "SPAS-12" },
        { 44, 46, "HS-10" },
        { 47, 48, "AUG" },
        { 50, 51, "Galil" },
        { 52, 53, "Commando" },
        { 54, 55, "FN FAL" },
        { 56, 57, "Dragunov" },
        { 58, 59, "L96A1" },
        { 60, 61, "RPK" },
        { 62, 63, "HK21" },
        { 64, 65, "M72 LAW" },
        { 66, 67, "China Lake" },
        { 68, 69, "Ray Gun" },
        { 70, 71, "Crossbow" },
        { 72, 73, "VR-11" },
        { 74, 75, "Scavenger" },
        { 77, 78, "Ballistic Knife" },
        { 79, 80, "Ballistic Knife" }
	};
}