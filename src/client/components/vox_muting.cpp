#include <std_include.hpp>

namespace vox_muting
{
	static std::vector<const char*> char_vox_aliases = {
		"vox_plr_"
	};

	static std::vector<const char*> zombie_vox_aliases = {
		"zmb_vocals_",
		"vox_romero_",
		"vox_director_"
	};

	bool should_sound_play(const char* sound_alias)
	{
		bool mute_char_vox = game::GetDvarInt("cg_muteCharacterVoices") == 1;
		bool mute_zombie_vox = game::GetDvarInt("cg_muteZombieScreams") == 1;

		if (mute_char_vox)
		{
			for (const auto& alias : char_vox_aliases)
			{
				if (_strnicmp(sound_alias, alias, strlen(alias)) == 0)
				{
					return false;
				}
			}
		}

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

		return true;
	}
}