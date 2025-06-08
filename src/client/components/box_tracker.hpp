#pragma once

namespace box_tracker
{
    extern bool track_averages;

    void draw_display_options();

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
    inline std::vector<WeaponInfo_s> theater_weapons = {
        {  9, 10, "Python" },
        { 11, 12, "CZ75" },
        { 18, 19, "G11" },
        { 20, 21, "FAMAS" },
        { 33, 34, "Spectre" },
        { 36, 38, "CZ75x2" },
        { 43, 44, "SPAS-12" },
        { 45, 47, "HS-10" },
        { 48, 49, "AUG" },
        { 51, 52, "Galil" },
        { 53, 54, "Commando" },
        { 55, 56, "FN FAL" },
        { 57, 58, "Dragunov" },
        { 59, 60, "L96A1" },
        { 61, 62, "RPK" },
        { 63, 64, "HK21" },
        { 65, 66, "M72 LAW" },
        { 67, 68, "China Lake" },
        { 70, 71, "Ray Gun" },
        { 72, 72, "Thundergun" },
        { 74, 75, "Crossbow" },
        { 76, 77, "Ballistic Knife" },
        { 78, 79, "Ballistic Knife (Special)" }
	};

    inline std::vector<WeaponInfo_s> pentagon_weapons = {
        {  8,  9, "Python" },
        { 10, 11, "CZ75" },
        { 17, 18, "G11" },
        { 19, 20, "FAMAS" },
        { 30, 31, "Spectre" },
        { 33, 35, "CZ75x2" },
        { 40, 41, "SPAS-12" },
        { 42, 44, "HS-10" },
        { 45, 46, "AUG" },
        { 48, 49, "Galil" },
        { 50, 51, "Commando" },
        { 52, 53, "FN FAL" },
        { 54, 55, "Dragunov" },
        { 56, 57, "L96A1" },
        { 58, 59, "RPK" },
        { 60, 61, "HK21" },
        { 62, 63, "M72 LAW" },
        { 64, 65, "China Lake" },
        { 67, 68, "Ray Gun" },
        { 69, 70, "Winter's howl" },
        { 72, 73, "Crossbow" },
        { 74, 75, "Ballistic Knife" },
        { 76, 77, "Ballistic Knife (Special)" }
	};

	inline std::vector<WeaponInfo_s> cosmodrome_weapons = {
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

    inline std::vector<WeaponInfo_s> coast_weapons = {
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
        { 64, 65, "M72 LAW" },
        { 66, 67, "China Lake" },
        { 68, 69, "Ray Gun" },
        { 70, 71, "Crossbow" },
        { 72, 73, "VR-11" },
        { 74, 75, "Scavenger" },
        { 77, 78, "Ballistic Knife" },
        { 79, 80, "Ballistic Knife (Special)" }
	};

    inline std::vector<WeaponInfo_s> temple_weapons = {
        {  8,  9, "Python" },
        { 10, 11, "CZ75" },
        { 17, 18, "G11" },
        { 19, 20, "FAMAS" },
        { 30, 31, "Spectre" },
        { 33, 35, "CZ75x2" },
        { 40, 41, "SPAS-12" },
        { 42, 44, "HS-10" },
        { 45, 46, "AUG" },
        { 48, 49, "Galil" },
        { 50, 51, "Commando" },
        { 52, 53, "FN FAL" },
        { 54, 55, "Dragunov" },
        { 56, 57, "L96A1" },
        { 58, 59, "RPK" },
        { 60, 61, "HK21" },
        { 62, 63, "M72 LAW" },
        { 64, 65, "China Lake" },
        { 67, 68, "Ray Gun" },
        { 69, 70, "31-79 Jgb 215" },
        { 71, 72, "Crossbow" },
        { 73, 74, "Ballistic Knife" },
        { 75, 76, "Ballistic Knife (Special)" }
	};

    inline std::vector<WeaponInfo_s> moon_weapons = {
        {  9, 10, "Python" },
        { 11, 12, "CZ75" },
        { 18, 19, "G11" },
        { 20, 21, "FAMAS" },
        { 33, 34, "Spectre" },
        { 36, 38, "CZ75x2" },
        { 43, 44, "SPAS-12" },
        { 45, 47, "HS-10" },
        { 48, 49, "AUG" },
        { 51, 52, "Galil" },
        { 53, 54, "Commando" },
        { 55, 56, "FN FAL" },
        { 57, 58, "Dragunov" },
        { 59, 60, "L96A1" },
        { 61, 62, "RPK" },
        { 63, 64, "HK21" },
        { 65, 66, "M72 LAW" },
        { 67, 68, "China Lake" },
        { 69, 70, "Ballistic Knife" },
        { 71, 72, "Ballistic Knife (Special)" },
        { 73, NO_PAP_ID, "Gersh" },
        { 74, 75, "Ray Gun" },
        { 76, NO_PAP_ID, "QED" },
        { 78, 81, "Wavegun" }
	};

    inline std::vector<WeaponInfo_s> prototype_weapons = {
        {  5, NO_PAP_ID, "Python" },
        {  6, NO_PAP_ID, "CZ75" },
        {  7, NO_PAP_ID, "G11" },
        {  8, NO_PAP_ID, "FAMAS" },
        {  9, NO_PAP_ID, "Spectre" },
        { 11, NO_PAP_ID, "CZ75x2" },
        { 12, NO_PAP_ID, "SPAS-12" },
        { 13, NO_PAP_ID, "HS-10" },
        { 14, NO_PAP_ID, "AUG" },
        { 15, NO_PAP_ID, "Galil" },
        { 16, NO_PAP_ID, "Commando" },
        { 17, NO_PAP_ID, "FN FAL" },
        { 18, NO_PAP_ID, "Dragunov" },
        { 19, NO_PAP_ID, "L96A1" },
        { 20, NO_PAP_ID, "RPK" },
        { 21, NO_PAP_ID, "HK21" },
        { 22, NO_PAP_ID, "M72 LAW" },
        { 23, NO_PAP_ID, "China Lake" },
        { 25, NO_PAP_ID, "Ray Gun" },
        { 26, NO_PAP_ID, "Crossbow" },
        { 27, NO_PAP_ID, "Ballistic Knife" },
        { 37, NO_PAP_ID, "Thundergun" }
	};

    inline std::vector<WeaponInfo_s> asylum_weapons = {
        {  5, NO_PAP_ID, "Python" },
        {  6, NO_PAP_ID, "CZ75" },
        {  7, NO_PAP_ID, "G11" },
        {  8, NO_PAP_ID, "FAMAS" },
        {  9, NO_PAP_ID, "Spectre" },
        { 11, NO_PAP_ID, "CZ75x2" },
        { 12, NO_PAP_ID, "SPAS-12" },
        { 13, NO_PAP_ID, "HS-10" },
        { 14, NO_PAP_ID, "AUG" },
        { 15, NO_PAP_ID, "Galil" },
        { 16, NO_PAP_ID, "Commando" },
        { 17, NO_PAP_ID, "FN FAL" },
        { 18, NO_PAP_ID, "Dragunov" },
        { 19, NO_PAP_ID, "L96A1" },
        { 20, NO_PAP_ID, "RPK" },
        { 21, NO_PAP_ID, "HK21" },
        { 22, NO_PAP_ID, "M72 LAW" },
        { 23, NO_PAP_ID, "China Lake" },
        { 25, NO_PAP_ID, "Ray Gun" },
        { 26, NO_PAP_ID, "Crossbow" },
        { 27, NO_PAP_ID, "Ballistic Knife" },
        { 39, NO_PAP_ID, "Winter's Howl" }
	};

    inline std::vector<WeaponInfo_s> sumpf_weapons = {
        {  6, NO_PAP_ID, "Python" },
        {  7, NO_PAP_ID, "CZ75" },
        {  8, NO_PAP_ID, "G11" },
        {  9, NO_PAP_ID, "FAMAS" },
        { 10, NO_PAP_ID, "Spectre" },
        { 12, NO_PAP_ID, "CZ75x2" },
        { 13, NO_PAP_ID, "SPAS-12" },
        { 14, NO_PAP_ID, "HS-10" },
        { 15, NO_PAP_ID, "AUG" },
        { 16, NO_PAP_ID, "Galil" },
        { 17, NO_PAP_ID, "Commando" },
        { 18, NO_PAP_ID, "FN FAL" },
        { 19, NO_PAP_ID, "Dragunov" },
        { 20, NO_PAP_ID, "L96A1" },
        { 21, NO_PAP_ID, "RPK" },
        { 22, NO_PAP_ID, "HK21" },
        { 23, NO_PAP_ID, "M72 LAW" },
        { 24, NO_PAP_ID, "China Lake" },
        { 26, NO_PAP_ID, "Ray Gun" },
        { 27, NO_PAP_ID, "Crossbow" },
        { 28, NO_PAP_ID, "Ballistic Knife" },
        { 39, NO_PAP_ID, "Wunderwaffe DG-2" }
	};

    inline std::vector<WeaponInfo_s> factory_weapons = {
        {  6, 31, "Python" },
        {  7, 32, "CZ75" },
        {  8, 33, "G11" },
        {  9, 34, "FAMAS" },
        { 10, 35, "Spectre" },
        { 12, 37, "CZ75x2" },
        { 13, 38, "SPAS-12" },
        { 14, 40, "HS-10" },
        { 15, 41, "AUG" },
        { 16, 43, "Galil" },
        { 17, 44, "Commando" },
        { 18, 45, "FN FAL" },
        { 19, 46, "Dragunov" },
        { 20, 47, "L96A1" },
        { 21, 48, "RPK" },
        { 22, 49, "HK21" },
        { 23, 50, "M72 LAW" },
        { 24, 51, "China Lake" },
        { 26, 52, "Crossbow" },
        { 27, 53, "Ballistic Knife" },
        { 28, 54, "Ballistic Knife (Special)" },
        { 76, 77, "Ray Gun" },
        { 78, 79, "Wunderwaffe DG-2" }
	};
}