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
				"Reverse the labels of T5M debug info.");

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

		std::vector<const char*> non_cheats =
		{
			"cg_fov",
			"aim_automelee_enabled"
		};

		void remove_cheat_from_non_cheats()
		{
			constexpr unsigned int cheat_flag = DVAR_CHEAT;

			for (auto dvar_name : non_cheats)
			{
				if (game::dvar_s* dvar = game::Dvar_FindVar(dvar_name))
				{
					if (dvar->flags & cheat_flag)
					{
						game::remove_dvar_flags(dvar, cheat_flag);

#if T5M_DEBUG == 1
						char buffer[1025];
						snprintf(buffer, sizeof(buffer), "Removed cheat flag from dvar \"%s\"", dvar_name);
						printf("%s\n", buffer);
#endif
					}
				}
			}
		}

		void remove_readonly_flags()
		{
			constexpr unsigned int flags[] = { 0x10, 0x40, 0x08 }; // 0x08 is from 0x18 = 0x10 | 0x08

			/* make it so cheats can be toggled on and off at will
			   reminder though, there will be a watermark until game restart
			*/
			if (game::dvar_s* sv_cheats = game::Dvar_FindVar("sv_cheats"))
			{
				for (unsigned int flag : flags)
				{
					if (sv_cheats->flags & flag)
					{
						game::remove_dvar_flags(sv_cheats, flag);
					}
				}
			}

			/* make it so they can change their name ingame */
			if (game::dvar_s* name = game::Dvar_FindVar("name"))
			{
				for (unsigned int flag : flags)
				{
					if (name->flags & flag)
					{
						game::remove_dvar_flags(name, flag);
					}
				}
			}
		}


		void modify_vanilla_flags()
		{
			/* remove readonly from certain dvars */
			remove_readonly_flags();

			/* remove cheats from flags that are not cheats */
			remove_cheat_from_non_cheats();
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
			/* set certain vanilla dvar flags */
			modify_vanilla_flags();

			/* make sure players don't cheat */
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
			modify_vanilla_flags();
			Sleep(10);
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