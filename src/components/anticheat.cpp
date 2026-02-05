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

			if (!cg_drawIdentifier || !cg_flashScriptHashes)
			{
				return;
			}

#ifdef CT5_DEBUG
			// im doing fast_restart a lot when debugging
			if (game::is_strat_tester())
			{
				game::Dvar_SetBool(cg_drawIdentifier, false);
				game::Dvar_SetInt(cg_flashScriptHashes, 0);
				return;
			}
#endif

			game::Dvar_SetBool(cg_drawIdentifier, true);
			game::Dvar_SetInt(cg_flashScriptHashes, 1);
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
			}
		}
	};
}

REGISTER_COMPONENT(anticheat::component)
