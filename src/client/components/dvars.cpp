#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"
#include <utils/memory.hpp>

namespace dvars
{
	namespace
	{
		std::vector<const char*> protected_dvars = {};

		void register_custom_dvars()
		{
			game::Dvar_RegisterInt("cg_reverseLabels", 0, 0, 1, DVAR_ARCHIVE,
				"Reverse labels of T5M debug text.");

			game::Dvar_RegisterInt("cg_drawIdentifier", 1, 0, 1, DVAR_ARCHIVE,
				"Draw identifier for splice prevention.");

			game::Dvar_RegisterInt("cg_drawBoxError", 0, 0, 1, DVAR_ARCHIVE,
				"Draw live box error tracker.");

			game::Dvar_RegisterInt("cg_drawReset", 0, 0, 1, DVAR_ARCHIVE,
				"Draw current game reset info.");

			game::Dvar_RegisterInt("cg_drawGSpawn", 0, 0, 1, DVAR_ARCHIVE,
				"Draw the current amount of entities towards the G_Spawn error.");

			game::Dvar_RegisterInt("cg_drawFrameTime", 0, 0, 1, DVAR_ARCHIVE,
				"Draw current frame time for the 25 day black screen.");

			game::Dvar_RegisterInt("cg_drawGameTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draw an automatic game timer.");

			game::Dvar_RegisterInt("cg_drawRoundTimer", 0, 0, 1, DVAR_ARCHIVE,
				"Draw an automatic round timer. This gets disabled on Moon.");
		}

		void patch_readonly_dvars()
		{
			game::remove_dvar_flags(game::Dvar_FindVar("sv_cheats"), (0x10 | 0x40 | 0x18));
			game::remove_dvar_flags(game::Dvar_FindVar("name"), (0x10 | 0x40 | 0x18));
		}

		void protect_vanilla_dvars()
		{
			const char* dvar = "";

			//
			// register the dvars that are set in gsc here
			//

			/* toggle for moving mystery box */
			dvar = "magic_chest_movable";
			game::Dvar_RegisterInt(dvar, 1, 0, 1, DVAR_CHEAT, "");
			protected_dvars.push_back(dvar);

			//
			// cheat protect any vanilla dvars
			//

			/* no printing of god mode, demigod, etc. */
			dvar = "cl_noprint";
			game::add_dvar_flags(game::Dvar_FindVar(dvar), DVAR_CHEAT);
			protected_dvars.push_back(dvar);

			/* toggle for AI entity spawning */
			dvar = "ai_disableSpawn";
			game::add_dvar_flags(game::Dvar_FindVar(dvar), DVAR_CHEAT);
			protected_dvars.push_back(dvar);
		}

		void modify_vanilla_dvars()
		{
			// remove readonly and others from sv_cheats
			patch_readonly_dvars();

			// remove cheat protection from cg_fov
			game::remove_dvar_flags(game::Dvar_FindVar("cg_fov"), DVAR_CHEAT);

			// make sure players dont use certain dvars
			protect_vanilla_dvars();
		}

		void patch_devmap_cheats()
		{
			game::dvar_s* sv_cheats = game::Dvar_FindVar("sv_cheats");
			game::remove_dvar_flags(sv_cheats, (0x10 | 0x40 | 0x18));
			game::Dvar_SetBool(sv_cheats, false);
		}

		void readonly_dvars_fixer()
		{
			if (*game::G_LevelTime == 25)
			{
				patch_readonly_dvars();
			}
		}

		int prev_sv_cheats = 0;
		void reset_cheats()
		{
			int sv_cheats = game::Dvar_GetInt("sv_cheats");

			// if we are disabling cheats then reset all values
			if (sv_cheats != prev_sv_cheats && sv_cheats == 0)
			{
				for (const char* protected_dvar : protected_dvars)
				{
					game::dvar_s* dvar = game::Dvar_FindVar(protected_dvar);

					// reset
					game::Dvar_SetInt(protected_dvar, dvar->reset.integer);

					// print
					char buffer[2048];
					sprintf(buffer, "Reset dvar \"%s\".", protected_dvar);
					game::Com_PrintError(game::CON_CHANNEL_CONSOLEONLY, buffer);
				}
			}

			// set prev value
			prev_sv_cheats = sv_cheats;
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// custom t5m dvars
			register_custom_dvars();

			// fix sv_cheats when a map is loaded
			scheduler::loop(readonly_dvars_fixer, scheduler::async);
			scheduler::loop(reset_cheats, scheduler::async);

			// prevents sv_cheats from being set to 1 via devmap commands
			utils::memory::patch_call(0x87C798, reinterpret_cast<unsigned int>(patch_devmap_cheats));
		}

		void post_load() override
		{
			// do this here so we know all vanilla dvars are registered
			modify_vanilla_dvars();
		}
	};
}

REGISTER_COMPONENT(dvars::component)