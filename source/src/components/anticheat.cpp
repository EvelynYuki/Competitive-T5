#include <std_include.hpp>

#include "rounds.hpp"
#include "notify.hpp"

#include <utils/timer.hpp>

namespace anticheat
{
	namespace
	{
		void set_pluto_dvars()
		{
			const auto* cg_drawIdentifier = game::Dvar_FindVar("cg_drawIdentifier");
			const auto* cg_flashScriptHashes = game::Dvar_FindVar("cg_flashScriptHashes");
			const auto disable = game::in_strat_tester();

			if (!cg_drawIdentifier || !cg_flashScriptHashes)
			{
				return;
			}

			game::Dvar_SetBool(cg_drawIdentifier, !disable);
			game::Dvar_SetInt(cg_flashScriptHashes, disable ? 0 : 1);
		}

		void flash_hashes()
		{
			// pluto automatically executes "1" by default
			game::command::execute("flashScriptHashes");
		}

		bool should_flash_hashes()
		{
			static std::unordered_set<int> sr_rounds =
			{
				28,
				48,
				68,
				98
			};

			const auto round = rounds::round_number;
			const auto late_round = round > 100 && round % 10 == 8;
			const auto sr_round = sr_rounds.contains(round);

			return sr_round || late_round;
		}

		void check_plugin_count()
		{
			const auto plugins_path = game::get_pluto_path() / "plugins";
			const auto plugins_list = utils::io::list_files(plugins_path);
			const auto plugin_count = plugins_list.size();

			if (plugin_count > 1)
			{
				game::show_error(
					"CT5 must be the only plugin loaded.\n"
					"Remove any other plugins and try again."
				);
			}
		}

		void check_pluto_version()
		{
			const auto version = game::get_pluto_version();
			if (version < MIN_PLUTO_VER)
			{
				const auto msg = std::format(
					"CT5 only supports Plutonium r{} or higher.",
					MIN_PLUTO_VER
				);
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
			check_plugin_count();
			set_pluto_dvars();

			// flash at the end of a game
			notify::on("end_game", flash_hashes);
		}

		void on_game_init() override
		{
			// avoids false positives with fast_restart and cheat state
			game::Dvar_SetBoolByName("sv_cheats", false);

			set_pluto_dvars();
		}

		void on_round_end() override
		{
			if (should_flash_hashes())
			{
				flash_hashes();
			}
		}
	};
}

REGISTER_COMPONENT(anticheat::component)
