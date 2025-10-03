#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/monitors/sound_monitor.hpp>
#include <components/misc/vox_muting.hpp>

#include <utils/string.hpp>
#include <utils/hook.hpp>

namespace sound_monitor
{
    namespace
    {
        static std::unordered_map<std::string, std::vector<std::function<void()>>> sound_listeners{};
        std::mutex listener_mutex;
        utils::hook::detour sd_start_alias_hook;

        // get all functions assigned to the value of sound_name and call them
        void process_sound(const char* sound_name)
        {
            if (!sound_name)
            {
                return;
            }

            std::lock_guard lock(listener_mutex);
            const auto it = sound_listeners.find(sound_name);
            if (it != sound_listeners.end())
            {
                for (const auto& callback : it->second)
                {
                    callback();
                }
            }
        }

        int sd_start_alias_stub(game::SndStartAliasInfo* startAliasInfo, LONG voice)
        {
            // get the sound alias and run it through our listeners
            const char* sound_alias = startAliasInfo->alias->name;

            if (sound_alias)
            {
                process_sound(sound_alias);

                // for muting certain vox sounds from playing
                if (!vox_muting::should_sound_play(sound_alias))
                {
                    return -1;
                }
            }

#if PLUGIN_DEBUG == 2
            const char* sound_path = startAliasInfo->alias->soundFile->u.loadSnd->name;

            if (sound_alias && sound_path)
            {
                game::Com_Printf(1, "Sound played: %s, path: %s\n", sound_alias, sound_path);
            }
#endif

            return sd_start_alias_hook.invoke<int>(startAliasInfo, voice);
        }
    }

    void add_listener(const std::string& sound_name, std::function<void()> callback)
    {
        std::lock_guard lock(listener_mutex);
        sound_listeners[sound_name].emplace_back(std::move(callback));
    }

    class component final : public client_component
    {
    public:
        void on_startup() override
        {
            sd_start_alias_hook.create(0x5642B0, sd_start_alias_stub);
        }
    };
}

REGISTER_COMPONENT(sound_monitor::component)