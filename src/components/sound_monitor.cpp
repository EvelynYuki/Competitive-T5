#include <std_include.hpp>

#include "sound_monitor.hpp"

#include <utils/string.hpp>
#include <utils/hook.hpp>

namespace sound_monitor
{
	namespace
	{
		static std::unordered_map<std::string, std::vector<callback_t>> sound_listeners;

		std::mutex listener_mutex;
		utils::hook::detour sd_start_alias_hook;

		void process_sound(const std::string& sound_name)
		{
			if (sound_name.empty())
			{
				return;
			}

			std::vector<std::function<void()>> callbacks;
			{
				std::lock_guard lock(listener_mutex);
				const auto it = sound_listeners.find(sound_name);

				if (it != sound_listeners.end())
				{
					callbacks = it->second;
				}
			}

			for (auto& cb : callbacks)
			{
				cb();
			}
		}

		int sd_start_alias_stub(game::SndStartAliasInfo* startAliasInfo, LONG voice)
		{
			const char* sound_alias = startAliasInfo->alias->name;

			if (sound_alias)
			{
				process_sound(sound_alias);
			}

#ifdef SOUND_DEBUG
			const char* sound_path = startAliasInfo->alias->soundFile->u.loadSnd->name;

			if (sound_alias && sound_path)
			{
				game::Com_Printf(1, "Sound played: %s, path: %s\n", sound_alias, sound_path);
			}
#endif

			return sd_start_alias_hook.invoke<int>(startAliasInfo, voice);
		}
	}

	void listen(const std::string& sound_name, callback_t callback)
	{
		std::lock_guard lock(listener_mutex);
		sound_listeners[sound_name].emplace_back(std::move(callback));
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			sd_start_alias_hook.create(0x5642B0, sd_start_alias_stub);
		}
	};
}

REGISTER_COMPONENT(sound_monitor::component)
