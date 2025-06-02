#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include "round_timer.hpp"

#include <utils/string.hpp>

namespace sound_monitor
{
    namespace
    {
        std::unordered_map<std::string, std::vector<std::function<void()>>> sound_listeners;
        std::mutex listener_mutex;

        // get all functions assigned to the value of sound_name and call them
        void process_sound(const char* sound_name)
        {
            std::lock_guard lock(listener_mutex);
            auto it = sound_listeners.find(sound_name);
            if (it != sound_listeners.end())
            {
                for (const auto& callback : it->second)
                {
                    callback();
                }
            }
        }

        // vox_plr_0_nomoney_2
        void add_listener(std::string sound_name, std::function<void()> callback)
        {
            std::lock_guard lock(listener_mutex);
            sound_listeners[sound_name].emplace_back(std::move(callback));
        }

        int(__cdecl* original_play_sound)(int*, LONG);
        int hooked_play_sound(int* alias_ptr, LONG target)
        {
            // get the sound alias and run it through our listeners
            int temp_ptr = *alias_ptr;
            const char* sound_alias = *(const char**)temp_ptr;
            sound_monitor::process_sound(sound_alias);

#if T5M_DEBUG == 1
            game::Com_Printf(1, "Sound played: %s\n", sound_alias);
#endif

            // call the original play sound
            return original_play_sound(alias_ptr, target);
        }
    }

    class component final : public client_component
    {
    public:
        void pre_load() override
        {
            // hook the function that plays sounds
            original_play_sound = reinterpret_cast<decltype(original_play_sound)>(
                Detours::X86::DetourFunction(0x40DEE0, (uintptr_t)hooked_play_sound)
            );

            // normal round start
            add_listener("mus_zombie_round_start", []() {
                std::thread thread = std::thread {
                    round_timer::round_start_normal
                };
                thread.detach();
            });

            // dog and doc round start
            add_listener("mus_zombie_dog_start", []() {
                std::thread thread = std::thread {
                    round_timer::round_start_dog_or_doc
                };
                thread.detach();
            });

            // monkey round start
            add_listener("zmb_ape_intro_sonicboom_fnt", []() {
                if (*game::G_LevelId != 189)
                {
                    return;
                }

                std::thread thread = std::thread {
                    round_timer::round_start_monks
                };
                thread.detach();
            });

            // normal round end
            add_listener("mus_zombie_round_over", []() {
                round_timer::round_end();
            });

            // monkey and dog round end
            add_listener("mus_zombie_dog_end", []() {
                round_timer::round_end();
            });

            // five doc bad round end
            add_listener("zmb_vox_pentann_thiefend_bad", []() {
                round_timer::round_end();
            });

            // five doc good round end
            add_listener("zmb_vox_pentann_thiefend_good", []() {
                round_timer::round_end();
            });
        }
    };
}

REGISTER_COMPONENT(sound_monitor::component)