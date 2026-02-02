#include <std_include.hpp>

#include "sound_monitor.hpp"

#include <utils/string.hpp>
#include <utils/hook.hpp>

namespace sound_monitor
{
	namespace
	{
		static std::unordered_map<std::string, std::vector<callback_t>> sound_listeners;
		utils::hook::detour sd_start_alias_hook;

		bool process_sound(const std::string& sound_name, game::SndStartAliasInfo* startAliasInfo)
		{
			const auto it = sound_listeners.find(sound_name);
			if (it == sound_listeners.end())
			{
				return true;
			}

			for (const auto& callback : it->second)
			{
				if (callback(startAliasInfo))
				{
					return false;
				}
			}

			return true;
		}

		int sd_start_alias_stub(game::SndStartAliasInfo* startAliasInfo, unsigned int voice)
		{
			const auto* sound_alias = startAliasInfo->alias->name;

			if (sound_alias && !process_sound(sound_alias, startAliasInfo))
			{
#ifdef SOUND_DEBUG
				game::Com_Printf(game::CON_CHANNEL_ERROR, "Sound cancelled: %s\n", sound_alias);
#endif
				return -1;
			}

#ifdef SOUND_DEBUG
			const auto* sound_path = startAliasInfo->alias->soundFile->u.loadSnd->name;

			if (sound_alias && sound_path)
			{
				game::Com_Printf(game::CON_CHANNEL_ERROR, "Sound played: %s, path: %s\n", sound_alias, sound_path);
			}
#endif

			return sd_start_alias_hook.invoke<int>(startAliasInfo, voice);
		}
	}

	void listen(const std::string& sound_name, callback_t callback)
	{
		sound_listeners[sound_name].emplace_back(std::move(callback));
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			sd_start_alias_hook.create(game::SD_StartAlias, sd_start_alias_stub);
		}
	};
}

REGISTER_COMPONENT(sound_monitor::component)
