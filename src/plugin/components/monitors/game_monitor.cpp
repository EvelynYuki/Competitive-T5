#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "components/scheduler.hpp"
#include "game_monitor.hpp"
#include "sound_monitor.hpp"

namespace game_monitor
{
	int round_number = 0;

	namespace
	{
		int last_level_time = 0;

		void check_for_restarts()
		{
			// get level time
			const int level_time = *game::G_LevelTime;

			// reset timer on level restart
			if (level_time < last_level_time)
			{
				last_level_time = level_time;
				round_number = 0;
				component_loader::level_restart();
				return;
			}

			// set the last level time
			last_level_time = level_time;
		}

		void add_round_listeners()
		{
			// normal round start
			sound_monitor::add_listener("mus_zombie_round_start", [] {
				round_number++;
			});

			// dog and doc round start
			sound_monitor::add_listener("mus_zombie_dog_start", [] {
				round_number++;
			});

			// monkey round start
			sound_monitor::add_listener("zmb_ape_intro_sonicboom_fnt", [] {
				if (*game::G_LevelID != COSMODROME_ID)
				{
					return;
				}

				round_number++;
			});
		}

		void(__cdecl* o_SV_SpawnServer)(
			const char* server, int mapIsPreloaded, int savegame
		);
		void hk_SV_SpawnServer(
			const char* server, int mapIsPreloaded, int savegame
		)
		{
			component_loader::on_map_load();
			o_SV_SpawnServer(server, mapIsPreloaded, savegame);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// hook for when a map is loaded
			o_SV_SpawnServer = reinterpret_cast<decltype(o_SV_SpawnServer)>(
				Detours::X86::DetourFunction(0x50F030, (uintptr_t)&hk_SV_SpawnServer)
			);

			scheduler::loop(check_for_restarts, scheduler::async);
			add_round_listeners();
		}
	};
}

REGISTER_COMPONENT(game_monitor::component)