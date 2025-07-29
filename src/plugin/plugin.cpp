#include <std_include.hpp>

#include <plutonium_sdk.hpp>
#include <loader/component_loader.hpp>
#include <utils/finally.hpp>
#include <utils/hook.hpp>
#include <utils/io.hpp>

using namespace plutonium::sdk::interfaces;
using namespace plutonium::sdk::types;

plutonium::sdk::iinterface* plutonium_ = nullptr;

namespace
{
    void waittil_frontend_load()
    {
        while (game::GetDvarInt("introscreen") == 0)
        {
            Sleep(10);
        }
    }

	void init()
	{
		try
		{
			const bool is_mp = *reinterpret_cast<int*>(0x401337) == 0x281488C0;

			// do not load on multiplayer
			if (is_mp)
			{
				return;
			}

			// activate components
			if (!component_loader::activate())
			{
				throw std::runtime_error("T5-Mod: Failed to activate.");
			}

			// load any components that can do stuff
			// before the game is fully loaded
			if (!component_loader::pre_load())
			{
				throw std::runtime_error("T5-Mod: Pre load failed.");
			}

			// wait til intro cutscene complete
			waittil_frontend_load();

			// load any components that need to wait
			// until after the game is fully loaded
			if (!component_loader::post_load())
			{
				throw std::runtime_error("T5-Mod: Post load failed.");
			}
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
        return "T5-Mod";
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
            "***************************\n"
            T5M_WATERMARK_FULL"\n"
            "Build Date: " __DATE__"\n"
            "***************************\n"
        );
    }

    void on_shutdown() override
    {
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
