#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>

#include <plugin.hpp>
#include <utils/string.hpp>

namespace config
{
	namespace
	{
		bool showing_config = false;
		bool config_initialized = false;

		void toggle_overlay()
		{
			t5m::pluto()->logging()->info("Toggling config window.\n");

			// auto pause the game to prevent any issues
			// also avoid pausing in the main menu
			if (const bool frontend = utils::string::compare(game::GetDvarString("mapname"), "frontend");
				game::GetDvarInt("cl_paused") == 0 && !frontend)
			{
				game::Cbuf_AddText(0, "pause");
			}
		}

		bool key_pressed = false;
		bool last_show_state = false;
        void check_toggle_key()
		{
			// prevent showing config too early
			if (!config_initialized)
			{
				return;
			}

			// write the config if closing
			if (last_show_state != showing_config)
			{
				last_show_state = showing_config;

				if (!showing_config)
				{
					game::Cbuf_AddText(0, "writeconfig config.cfg");
				}
			}

			if (!key_pressed && GetAsyncKeyState(VK_F9) & 1)
			{
				toggle_overlay();
				key_pressed = true;
			}
			else if (!(GetAsyncKeyState(VK_F9) & 1))
			{
				key_pressed = false;
			}
        }
    }

    class component final : public client_component
    {
    public:
        void on_startup() override
        {
			// opening menu via F9 key
			t5m::scheduler::loop(check_toggle_key, t5m::scheduler::async);
        }
    };
}

REGISTER_COMPONENT(config::component)