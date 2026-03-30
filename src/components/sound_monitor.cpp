#include <std_include.hpp>

#ifndef CT5_LITE

#include "sound_monitor.hpp"

#include <utils/string.hpp>
#include <utils/hook.hpp>

namespace sound_monitor
{
	namespace
	{
		static std::unordered_map<std::string, std::vector<callback_t>> sound_listeners;
		static std::vector<std::pair<std::string, callback_t>> sound_prefix_listeners;
		utils::hook::detour sd_start_alias_hook;

#ifdef SOUND_DEBUG
		void print_sound_info(game::SndStartAliasInfo* info)
		{
			const auto* alias = info->alias->name;
			const auto* path = info->alias->soundFile->u.loadSnd->name;
			const auto origin = game::vec3_t{ info->org[0], info->org[1], info->org[2] };

			const auto msg = std::format(
				"SOUND PLAYED:\n"
				"     alias: {}\n"
				"     path: {}\n"
				"     origin: ({}, {}, {})\n",
				alias,
				path,
				origin.x,
				origin.y,
				origin.z
			);
			plugin::get()->get_interface()->logging()->warn(msg);
		}
#endif

		bool process_sound(game::SndStartAliasInfo* startAliasInfo)
		{
			const auto* sound_alias = startAliasInfo->alias->name;
			if (!sound_alias)
			{
				return false;
			}

			const std::string name = sound_alias;
			const auto it = sound_listeners.find(name);
			if (it != sound_listeners.end())
			{
				for (const auto& callback : it->second)
				{
					if (callback(startAliasInfo))
					{
#ifdef SOUND_DEBUG
						plugin::get()->get_interface()->logging()->warn(std::format("Sound cancelled: {}\n", sound_alias));
#endif

						return false;
					}
				}
			}

			for (const auto& [prefix, callback] : sound_prefix_listeners)
			{
				if (name.starts_with(prefix))
				{
					if (callback(startAliasInfo))
					{
#ifdef SOUND_DEBUG
						plugin::get()->get_interface()->logging()->warn(std::format("Prefixed sound cancelled: {}\n", sound_alias));
#endif
						return false;
					}
				}
			}

			return true;
		}

		int sd_start_alias_stub(game::SndStartAliasInfo* startAliasInfo, unsigned int voice)
		{
			if (!process_sound(startAliasInfo))
			{
				return -1;
			}

#ifdef SOUND_DEBUG
			print_sound_info(startAliasInfo);
#endif

			return sd_start_alias_hook.invoke<int>(startAliasInfo, voice);
		}
	}

	void listen(const std::string& sound_name, callback_t callback)
	{
		sound_listeners[sound_name].emplace_back(std::move(callback));
	}

	void listen_prefix(const std::string& prefix, callback_t callback)
	{
		sound_prefix_listeners.emplace_back(prefix, std::move(callback));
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

#endif
