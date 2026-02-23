#include <std_include.hpp>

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
			plutonium_->callbacks()->on_game_init(component_loader::on_game_init);

			// map shutdown (all quit outs)
			plutonium_->callbacks()->on_game_shutdown(component_loader::on_game_shutdown);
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

				game::rendering::setup_fonts();

				// component startup
				if (!setup_components())
				{
					return;
				}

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
			plutonium_->callbacks()->on_after_dvar_init([]()-> void
			{
				plutonium_->scheduler()->once(init);
			});
		}

		void on_shutdown() override
		{
			component_loader::on_shutdown();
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
