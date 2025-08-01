#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>
#include <components/monitors/round_monitor.hpp>
#include <components/monitors/sound_monitor.hpp>
#include <plugin.hpp>

namespace round_monitor
{
	int round_number = 0;

	namespace
	{
		void add_round_listeners()
		{
			// normal round start
			sound_monitor::add_listener("mus_zombie_round_start",
				[] {
					round_number++;
				}
			);

			// dog and doc round start
			sound_monitor::add_listener("mus_zombie_dog_start",
				[] {
					round_number++;
				}
			);

			// monkey round start
			sound_monitor::add_listener("zmb_ape_intro_sonicboom_fnt",
				[] {
					if (*game::G_LevelID != COSMODROME_ID)
					{
						return;
					}

					round_number++;
				}
			);
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			add_round_listeners();
		}

		void on_map_init() override
		{
			round_number = 0;
		}

		void on_map_shutdown() override
		{
			round_number = 0;
		}
	};
}

REGISTER_COMPONENT(round_monitor::component)