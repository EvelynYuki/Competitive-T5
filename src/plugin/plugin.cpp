#include <std_include.hpp>

#include "plugin.hpp"
#include <loader/component_loader.hpp>

#include <utils/finally.hpp>
#include <utils/hook.hpp>
#include <utils/io.hpp>

namespace plugin
{
	static plutonium::sdk::iinterface* plutonium_ = nullptr;
	static std::unique_ptr<plutonium::sdk::plugin> plugin_;

	plutonium::sdk::iinterface* pluto()
	{
		return plutonium_;
	}

	namespace
	{
		void setup_game_callbacks()
		{
			// map init (fast_restart, map_restart, etc.)
			plutonium_->callbacks()->on_game_init(
				[]([[maybe_unused]] int level_time, [[maybe_unused]] int restart)
				{

				}
			);

			// map shutdown (all quit outs)
			plutonium_->callbacks()->on_game_shutdown(
				[]([[maybe_unused]] int freeing_scripts)
				{

				}
			);
		}

		void init()
		{
			try
			{
				// do not load on multiplayer
				if (game::is_multiplayer())
				{
					plutonium_->logging()->error("This plugin is not supported on Multiplayer!");
					return;
				}

				// component setup, init first is important because that "activates" them
				component_loader::init();

				// the components are ready - call startup functions
				component_loader::on_startup();

				// do this after so the components are ready for them
				setup_game_callbacks();
			}
			catch (std::exception& e)
			{
				SHOW_ERROR(e.what());
				ExitProcess(0);
			}
		}
	}

	class plugin_impl final : public plutonium::sdk::plugin
	{
	private:
		std::thread worker_;

	public:
		const char* plugin_name() override
		{
			return "Competitive T5";
		}

		bool is_game_supported(const plutonium::sdk::game game) override
		{
			return game == plutonium::sdk::game::t5;
		}

		void on_startup(plutonium::sdk::iinterface* interface_ptr, [[maybe_unused]] plutonium::sdk::game game) override
		{
			plutonium_ = interface_ptr;

			// startup
			plutonium_->logging()->info(
				"Version " GIT_TAG " - Build Date: " __DATE__
			);

			// init plugin
			worker_ = std::thread{ init };
		}

		void on_shutdown() override
		{
			component_loader::on_shutdown();

			if (worker_.joinable())
			{
				worker_.join();
			}
		}
	};

	PLUTONIUM_API plutonium::sdk::plugin* on_initialize()
	{
		return (plugin_ = std::make_unique<plugin_impl>()).get();
	}
}

BOOL APIENTRY DllMain(HMODULE, DWORD, LPVOID)
{
	return TRUE;
}
