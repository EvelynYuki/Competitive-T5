#include <std_include.hpp>

#include "updater/updater.hpp"

#include <utils/finally.hpp>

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
				// for some reason the dev fonts are destroyed
				// and we want the hud to be able to use those
				game::rendering::setup_fonts();

				if (!setup_components())
				{
					return;
				}

				component_loader::on_post_startup();

				setup_callbacks();
			}
			catch (std::exception& e)
			{
				game::show_error(e.what());
			}
		}
	}

	bool plugin::is_game_supported(const plutonium::sdk::game game)
	{
		return game == plutonium::sdk::game::t5 && !game::is_multiplayer();
	}

	void plugin::on_startup(plutonium::sdk::iinterface* interface_ptr, [[maybe_unused]] plutonium::sdk::game game)
	{
		this->interface_ = interface_ptr;

#ifndef DEBUG
		updater::on_startup();
#endif

		this->interface_->callbacks()->on_after_dvar_init([]
		{
			get()->get_interface()->scheduler()->once(init);
		});
	}

	void plugin::on_shutdown()
	{
		component_loader::on_shutdown();

#ifndef DEBUG
		updater::on_shutdown();
#endif
	}

	plutonium::sdk::iinterface* plugin::get_interface()
	{
		return this->interface_;
	}

	const char* plugin::plugin_name()
	{
		return "Competitive T5 " GIT_REVISION_STR;
	}

	plugin* get()
	{
		static plugin instance;
		return &instance;
	}
}
