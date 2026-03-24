#include <std_include.hpp>

#include <utils/timer.hpp>

namespace anticheat
{
	namespace
	{
		constexpr auto FLASH_INTERVAL = 5h;
		utils::timer::Timer timer;

		void set_pluto_dvars()
		{
			const auto* cg_drawIdentifier = game::Dvar_FindVar("cg_drawIdentifier");
			const auto* cg_flashScriptHashes = game::Dvar_FindVar("cg_flashScriptHashes");
			const auto disable = game::is_strat_tester();

			if (!cg_drawIdentifier || !cg_flashScriptHashes)
			{
				return;
			}

			game::Dvar_SetBool(cg_drawIdentifier, !disable);
			game::Dvar_SetInt(cg_flashScriptHashes, disable ? 0 : 1);
		}

		void flash_hashes()
		{
			game::Cbuf_AddText(0, "flashScriptHashes 1\n");
		}

		void reset_timer()
		{
			timer.stop();
			timer.reset();
			timer.start();
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
#ifndef CT5_DEBUG
			const auto version = game::get_pluto_version();
			if (version < MIN_PLUTO_VER)
			{
				const auto msg = std::format("This version of CT5 only supports Plutonium r{} or higher.", MIN_PLUTO_VER);
				SHOW_ERROR(msg.c_str());
				ExitProcess(0);
			}
#endif

			set_pluto_dvars();
			reset_timer();
		}

		void on_game_init() override
		{
			set_pluto_dvars();
			reset_timer();
		}

		void on_round_end() override
		{
			if (timer.elapsed() >= FLASH_INTERVAL)
			{
				flash_hashes();
				reset_timer();
			}
		}
	};
}

REGISTER_COMPONENT(anticheat::component)
