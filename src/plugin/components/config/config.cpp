#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>

#include "dvars.hpp"
#include "window.hpp"
#include <plugin.hpp>

#include <utils/string.hpp>

namespace config
{
	bool config_initialized = false;

	namespace
	{
		void show_config_window(int client_num)
		{
			if (!config_initialized)
			{
				return;
			}

			t5m::pluto()->logging()->info("Showing config window.");
			config::window::show();
		}
    }

	void save()
	{

	}

	void load()
	{

	}

	void init()
	{
		t5m::pluto()->logging()->info("Initializing/loading config.");
		load();

		std::thread{ config::window::init }.detach();
		config_initialized = true;
	}

    class component final : public client_component
    {
    public:
        void on_startup() override
        {
			// type "t5m" in the console
			t5m::pluto()->client_command()->register_client_command(
				"t5m",
				show_config_window
			);
        }

		void on_shutdown() override
		{
			save();
		}
    };
}

REGISTER_COMPONENT(config::component)