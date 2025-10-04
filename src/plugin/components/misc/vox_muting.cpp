#include <std_include.hpp>

#include <components/config/dvars.hpp>

#include <utils/string.hpp>

namespace vox_muting
{
	static std::vector<const char*> zombie_vox_aliases = {
		"zmb_vocals_",
		"zmb_zombie_astronaut_loop",
		"vox_director_",
		"vox_romero_",
		"zmb_director_light_hit",
	};

	static std::vector<const char*> excavator_alarm_aliases = {
		"evt_zone_alarm",
		"evt_digger_rattles_random"
	};

	bool should_sound_play(const char* sound_alias)
	{
		bool mute_char_vox = dvars::cg_muteCharacters->current.enabled;
		bool mute_zombie_vox = dvars::cg_muteZombies->current.enabled;
		bool mute_excavator_alarms = dvars::cg_muteExcavatorAlarms->current.enabled;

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
		if (mute_excavator_alarms)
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