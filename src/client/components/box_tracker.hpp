#pragma once

namespace box_tracker
{
#define TEDDY_BEAR_ID -100
#define NO_PAP_ID -200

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
	std::vector<WeaponInfo_s> theater_weapons = {

	};

	std::vector<WeaponInfo_s> pentagon_weapons = {

	};

	std::vector<WeaponInfo_s> cosmodrome_weapons = {
        {  7,  8, "Python" },
        {  9, 10, "CZ75" },
        { 16, 17, "G11" },
        { 18, 19, "FAMAS" },
        { 29, 30, "Spectre" },
        { 32, 34, "CZ75x2" },
        { 39, 40, "SPAS-12" },
        { 41, 43, "HS-10" },
        { 44, 45, "AUG" },
        { 47, 48, "Galil" },
        { 49, 50, "Commando" },
        { 51, 52, "FN FAL" },
        { 53, 54, "Dragunov" },
        { 55, 56, "L96A1" },
        { 57, 58, "RPK" },
        { 59, 60, "HK21" },
        { 61, 62, "M72 LAW" },
        { 63, 64, "China Lake" },
        { 65, NO_PAP_ID, "Gersh" },
        { 66, NO_PAP_ID, "Matrioshka" },
        { 67, 68, "Ray Gun" },
        { 69, 70, "Thundergun" },
        { 71, 72, "Crossbow" },
        { 73, 74, "Ballistic Knife" },
        { 75, 76, "Ballistic Knife (Special)" }
	};

	std::vector<WeaponInfo_s> coast_weapons = {
        {  8,  9, "Python" },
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
        { 64, 65, "M72 Law" },
        { 66, 67, "China Lake" },
        { 68, 69, "Ray Gun" },
        { 70, 71, "Crossbow" },
        { 72, 73, "VR-11" },
        { 74, 75, "Scavenger" },
        { 77, 78, "Ballistic Knife" },
        { 79, 80, "Ballistic Knife (Special)" }
	};

	std::vector<WeaponInfo_s> temple_weapons = {

	};

	std::vector<WeaponInfo_s> moon_weapons = {

	};

	std::vector<WeaponInfo_s> prototype_weapons = {

	};

	std::vector<WeaponInfo_s> asylum_weapons = {

	};

	std::vector<WeaponInfo_s> sumpf_weapons = {

	};

	std::vector<WeaponInfo_s> factory_weapons = {

	};
}