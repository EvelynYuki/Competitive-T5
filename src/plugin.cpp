#include <std_include.hpp>

#include <utils/finally.hpp>
#include <utils/hook.hpp>
#include <utils/io.hpp>

namespace plugin
{
	namespace
	{
		void setup_callbacks()
		{
			// map init (fast_restart, map_restart, etc.)
			get()->get_interface()->callbacks()->on_game_init(component_loader::on_game_init);

			// map shutdown (all quit outs)
			get()->get_interface()->callbacks()->on_game_shutdown(component_loader::on_game_shutdown);
		}

		bool setup_components()
		{
			return component_loader::init() && component_loader::on_startup();
		}

		void init()
		{
			try
			{
				// do not load on multiplayer
				if (game::is_multiplayer())
				{
					return;
				}

				// for some reason the dev fonts are destroyed
				// and we want the hud to be able to use those
				game::rendering::setup_fonts();

				if (!setup_components())
				{
					return;
				}

				setup_callbacks();
			}
			catch (std::exception& e)
			{
				SHOW_ERROR(e.what());
				ExitProcess(0);
			}
		}
	}

	bool plugin::is_game_supported(const plutonium::sdk::game game)
	{
		return game == plutonium::sdk::game::t5;
	}

	void plugin::on_startup(plutonium::sdk::iinterface* interface_ptr, [[maybe_unused]] plutonium::sdk::game game)
	{
		this->interface_ = interface_ptr;

		this->interface_->callbacks()->on_after_dvar_init([]()-> void
		{
			get()->get_interface()->scheduler()->once(init);
		});
	}

	void plugin::on_shutdown()
	{
		component_loader::on_shutdown();
	}

	plutonium::sdk::iinterface* plugin::get_interface()
	{
		return this->interface_;
	}

	const char* plugin::plugin_name()
	{
		return "Competitive T5";
	}

	plugin* get()
	{
		static plugin instance;
		return &instance;
	}
}
