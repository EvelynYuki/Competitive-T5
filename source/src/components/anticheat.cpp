#include <std_include.hpp>

#include "rounds.hpp"
#include "callbacks.hpp"

#include "overlay/cheat_sheet.hpp"

namespace components::anticheat
{
	static std::unordered_set<int> speedrun_rounds = { 28, 48, 68, 98 };

	namespace
	{
		void set_pluto_dvars()
		{
			const auto* cg_drawIdentifier = game::funcs::Dvar_FindVar("cg_drawIdentifier");
			const auto* cg_flashScriptHashes = game::funcs::Dvar_FindVar("cg_flashScriptHashes");
			const auto disable = game::in_strat_tester();

			if (!cg_drawIdentifier || !cg_flashScriptHashes)
			{
				return;
			}

			game::funcs::Dvar_SetBool(cg_drawIdentifier, !disable);
			game::funcs::Dvar_SetInt(cg_flashScriptHashes, disable ? 0 : 1);
		}

		void flash_hashes()
		{
			// pluto automatically executes "1" by default
			game::command::execute("flashScriptHashes");
		}

		bool should_flash_hashes()
		{
			const auto round = rounds::round_number;
			const auto late_round = round > 100 && round % 10 == 8;
			const auto sr_round = speedrun_rounds.contains(round);
			const auto coast_sr_round = game::get_map_name() == "zombie_coast"
				&& (round == 78 || round == 88);

			// don't flash right before an insta round
			if (cheat_sheet::insta_rounds.contains(round + 1))
			{
				return false;
			}

			return sr_round || late_round || coast_sr_round;
		}

		void check_pluto_version()
		{
			const auto full_version = game::get_dvar_string("version");
			const auto comp_id = "-oldstable";
			if (!utils::string::contains(full_version, comp_id))
			{
				const auto msg = std::format(
					"The plugin now only supports Competitive Plutonium, you are on the main version of the client.\n"
					"Please switch to Competitive Plutonium to continue playing, main Plutonium is now NOT ALLOWED.\n\n"
					"Upon closing this window, it will open the download page to the competitive launcher.");
				MessageBoxA(nullptr, msg.c_str(), "Competitive T5", MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);

				// open the page before closing
				ShellExecute(0, 0, "https://b2.wtf/tools/competitive-launcher", 0, 0, SW_SHOW);
				ExitProcess(0);
			}

			const auto version = game::get_pluto_version();
			if (version < MIN_PLUTO_VER)
			{
				const auto msg = std::format(
					"The plugin only supports Plutonium r{} or higher.", MIN_PLUTO_VER);
				game::show_error(msg);
			}
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			check_pluto_version();
			set_pluto_dvars();

			// flash at the end of a game
			callbacks::on_gsc_notify("end_game", flash_hashes);

			// end of all campaign missions
			callbacks::on_gsc_notifies(
			{
				"ill_be_fine",				// cuba.ff
				"step8_freedom",			// vorkuta.ff
				"start_dioramas",			// flashpoint.ff
				"tow_jeep_ended",			// khe_sanh.ff
				"player_in_boat",			// hue_city.ff
				"kill_rest",				// kowloon.ff
				"ship_explode",				// fullahead.ff
				"player_leaves_tunnel",		// creek_1.ff
				"player_fallen",			// river.ff
				"open_steiner",				// wmd.ff
				"cave_is_cleared",			// pow.ff
				"hudson_in_office",			// rebirth.ff
				"hudson_punch",				// int_escape.ff
				"water_stuff_go",			// underwaterbase.ff
			}, flash_hashes);
		}

		void on_game_init() override
		{
			// avoids false positives with fast_restart and cheat state
			if (!game::in_strat_tester())
			{
				game::funcs::Dvar_SetBoolByName("sv_cheats", false);
			}

			set_pluto_dvars();
		}

		void on_round_end() override
		{
			if (should_flash_hashes())
			{
				flash_hashes();
			}
		}

		component_priority priority() const override
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(components::anticheat::component)
