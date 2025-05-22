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

			game::Dvar_RegisterInt("cg_drawTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draw an automatic game timer.");

			game::Dvar_RegisterInt("cg_drawRoundTimer", 0, 0, 1, DVAR_ARCHIVE,
				"Draw an automatic round timer. This gets disabled on Moon.");

			game::Dvar_RegisterInt("cg_fixedBackspeed", 0, 0, 1, DVAR_ARCHIVE,
				"Toggles fixed backspeed to match Xbox 360/PS3.");
		}

		void remove_cheat_from_non_cheats()
		{
			std::vector<const char*> non_cheats =
			{
				"cg_fov",
				"cg_fovScale",
				"aim_automelee_enabled"
			};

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
			std::vector<const char*> dvars =
			{
				"sv_cheats", /* internal cheats toggle, shows watermark if toggled at all during a game */
				"name" /* so they can change their name ingame */
			};

			/* 0x08 is from 0x18 = 0x10 | 0x08 */
			constexpr unsigned int flags[] = { 0x10, 0x40, 0x08 };

			for (auto dvar_name : dvars)
			{
				if (game::dvar_s* dvar = game::Dvar_FindVar(dvar_name))
				{
					for (unsigned int flag : flags)
					{
						if (dvar->flags & flag)
						{
							game::remove_dvar_flags(dvar, flag);

#if T5M_DEBUG == 1
							char buffer[1025];
							snprintf(buffer, sizeof(buffer), "Removed read only flag from dvar \"%s\"", dvar_name);
							printf("%s\n", buffer);
#endif
						}
					}
				}
			}
		}

		void protect_dvar(const char* dvar_name)
		{
			game::dvar_s* dvar = game::Dvar_FindVar(dvar_name);

			// somehow this can be reached
			if (!dvar)
			{
				return;
			}

			game::add_dvar_flags(dvar, DVAR_CHEAT);
			protected_dvars.push_back(dvar_name);
		}

		void protect_vanilla_dvars()
		{
			/* no printing of god mode, demigod, etc. */
			protect_dvar("cl_noprint");

			/* toggle for AI entity spawning */
			protect_dvar("ai_disableSpawn");

			/* damage indicator time */
			protect_dvar("cg_hudDamageIconTime");

			/* developer debugging scripts */
			protect_dvar("developer_script");

			/* client tick rate */
			protect_dvar("timescale");

			/* client player speed */
			protect_dvar("g_speed");

			/* bleedout fov mechanic */
			protect_dvar("g_banzai_player_fov_buffer");
		}

		void patch_devmap_cheats()
		{
			game::dvar_s* sv_cheats = game::Dvar_FindVar("sv_cheats");
			game::remove_dvar_flags(sv_cheats, (0x10 | 0x40 | 0x18));
			game::Dvar_SetBool(sv_cheats, false);
		}

		void set_fixed_backspeed()
		{
			game::dvar_s* backSpeedScale =
				game::Dvar_FindVar("player_backSpeedScale");

			game::dvar_s* strafeSpeedScale =
				game::Dvar_FindVar("player_strafeSpeedScale");
			
			bool fixed_backspeed = game::Dvar_GetInt("cg_fixedBackspeed");
			float back_speed_scale = fixed_backspeed ? 1 : 0.7f;
			float strafe_speed_scale = fixed_backspeed ? 1 : 0.8f;

			if (backSpeedScale)
			{
				backSpeedScale->current.value = back_speed_scale;
			}

			if (strafeSpeedScale)
			{
				strafeSpeedScale->current.value = strafe_speed_scale;
			}
		}

		void dvar_update_thread()
		{
			/* remove the read only flag from specific dvars */
			remove_readonly_flags();

			/* remove cheats from flags that are not cheats */
			remove_cheat_from_non_cheats();

			/* watermark the scoreboard */
			game::Dvar_SetString("sv_hostname", T5M_WINDOW_TITLE);

			/* set fixed backspeed */
			set_fixed_backspeed();

			/* faster than vanilla tick rate */
			Sleep(10);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			/* custom t5m dvars */
			register_custom_dvars();

			/* stuff that needs to be constantly updated */
			scheduler::loop(dvar_update_thread, scheduler::async);

			/* prevents sv_cheats from being set on map load */
			utils::memory::patch_call(0x87C798, reinterpret_cast<unsigned int>(patch_devmap_cheats));
		}

		void post_load() override
		{
			/* when vanilla dvars are registered */
			protect_vanilla_dvars();
		}
	};
}

REGISTER_COMPONENT(dvars::component)