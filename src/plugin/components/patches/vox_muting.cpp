#include <std_include.hpp>

#include <utils/string.hpp>

namespace vox_muting
{
	static std::vector<const char*> zombie_vox_aliases = {
		"zmb_vocals_",
		"zmb_zombie_astronaut_loop"
	};

	static std::vector<const char*> excavator_alarm_aliases = {
		"evt_zone_alarm",
		"evt_digger_rattles_random"
	};

	bool should_sound_play(const char* sound_alias)
	{
		bool mute_char_vox = game::GetDvarInt("cg_muteCharacterVoices") == 1;
		bool mute_zombie_vox = game::GetDvarInt("cg_muteZombieScreams") == 1;
		bool mute_excavator_alarms = game::GetDvarInt("cg_muteExcavatorAlarms") == 1;

		// character voicelines
		if (mute_char_vox)
		{
			const char* alias = "vox_plr_";
			if (_strnicmp(sound_alias, alias, strlen(alias)) == 0)
			{
				return false;
			}
		}

		// zombie screams, including the astronaut, does not mute george though
		if (mute_zombie_vox)
		{
			for (const auto& alias : zombie_vox_aliases)
			{
				if (_strnicmp(sound_alias, alias, strlen(alias)) == 0)
				{
					return false;
				}
			}
		}

		// excavator alarms
		if (mute_excavator_alarms &&
			utils::string::compare(game::GetDvarString("mapname"), "zombie_moon"))
		{
			for (const auto& alias : excavator_alarm_aliases)
			{
				if (utils::string::compare(sound_alias, alias))
				{
					return false;
				}
			}
		}

		return true;
	}
}