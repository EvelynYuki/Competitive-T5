#include <std_include.hpp>

#include <plugin.hpp>
#include <loader/component_loader.hpp>
#include <utils/finally.hpp>
#include <utils/hook.hpp>
#include <utils/io.hpp>

plutonium::sdk::iinterface* plutonium_ = nullptr;

namespace t5m
{
	plutonium::sdk::iinterface* pluto()
	{
		return plutonium_;
	}
}

namespace
{
	void init()
	{
		try
		{
			const bool is_mp = *reinterpret_cast<int*>(0x401337) == 0x281488C0;

			// do not load on multiplayer
			if (is_mp)
			{
				plutonium_->logging()->info("This plugin is not supported on Multiplayer!");
				return;
			}

			// did some research, should do this because of the std::finally usage
			CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

			// activate components
			if (!component_loader::activate())
			{
				plutonium_->logging()->info("Components activation failed.");
				return;
			}

			if (!component_loader::on_startup())
			{
				plutonium_->logging()->info("Components startup failed.");
			}

			// setup game callbacks
			plutonium_->callbacks()->on_game_init(
				[]([[maybe_unused]] int level_time, [[maybe_unused]] int restart)
				{
					component_loader::on_map_init();
				}
			);

			plutonium_->callbacks()->on_game_shutdown(
				[]([[maybe_unused]] int freeing_scripts)
				{
					component_loader::on_map_shutdown();
				}
			);
		}
		catch (std::exception& e)
		{
			SHOW_ERROR(e.what());
			ExitProcess(0);
		}
	}
}

std::unique_ptr<plutonium::sdk::plugin> plugin_;

class plugin_impl final : public plutonium::sdk::plugin
{
public:
	const char* plugin_name() override
	{
		return MOD_NAME;
	}

	bool is_game_supported(const plutonium::sdk::game game) override
	{
		return game == plutonium::sdk::game::t5;
	}

	void on_startup(
		plutonium::sdk::iinterface* interface_ptr,
		[[maybe_unused]] plutonium::sdk::game game
	) override
	{
		plutonium_ = interface_ptr;

		// startup
		plutonium_->logging()->info(
			"Version " MOD_VERSION " - Build Date: " __DATE__
		);

		// init t5m
		std::thread{ init }.detach();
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

BOOL APIENTRY DllMain(HMODULE, DWORD, LPVOID)
{
	return TRUE;
}
