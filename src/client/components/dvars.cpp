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
				"Reverse the labels of T5-Mod debug info.");

			game::Dvar_RegisterInt("cg_drawIdentifier", 0, 0, 1, DVAR_ARCHIVE,
				"Draws unique game identifier for splice prevention.");

			game::Dvar_RegisterInt("cg_drawBoxError", 1, 0, 1, DVAR_ARCHIVE,
				"Draws the box error tracker.");

			game::Dvar_RegisterInt("cg_drawReset", 1, 0, 1, DVAR_ARCHIVE,
				"Draws current game reset info.");

			game::Dvar_RegisterInt("cg_drawGSpawn", 0, 0, 1, DVAR_ARCHIVE,
				"Draws the current amount of entities towards the G_Spawn error.");

			game::Dvar_RegisterInt("cg_drawFrameTime", 0, 0, 1, DVAR_ARCHIVE,
				"Draws current frame time for the 25 day black screen.");

			game::Dvar_RegisterInt("cg_drawTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draws an automatic game timer.");

			game::Dvar_RegisterFloat("cg_gameTimerX", 5.0f, 0.0f, 1280.0f, DVAR_ARCHIVE,
				"The X position of the game timer.");

			game::Dvar_RegisterFloat("cg_gameTimerY", 50.0f, 0.0f, 720.0f, DVAR_ARCHIVE,
				"The Y position of the game timer.");

			game::Dvar_RegisterInt("cg_drawRoundTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draw an automatic round timer. This gets disabled on Moon.");

			game::Dvar_RegisterFloat("cg_roundTimerX", 5.0f, 0.0f, 1280.0f, DVAR_ARCHIVE,
				"The X position of the round timer.");

			game::Dvar_RegisterFloat("cg_roundTimerY", 75.0f, 0.0f, 720.0f, DVAR_ARCHIVE,
				"The Y position of the round timer.");

			game::Dvar_RegisterInt("cg_fixedBackspeed", 1, 0, 1, DVAR_ARCHIVE,
				"Toggles fixed backspeed to match Xbox 360/PS3.");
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

		void fix_sv_cheats()
		{
			game::dvar_s* sv_cheats = game::Dvar_FindVar("sv_cheats");

			if (!sv_cheats)
			{
				return;
			}

			/* does it have read only? */
			if (sv_cheats->flags & DVAR_ROM)
			{
				game::remove_dvar_flags(sv_cheats, DVAR_ROM);
			}
		}

		void dvar_update_thread()
		{
			/* watermark the scoreboard */
			game::Dvar_SetString("sv_hostname", T5M_WINDOW_TITLE);

			/* remove sv_cheats read only flag */
			fix_sv_cheats();

			/* set fixed backspeed */
			set_fixed_backspeed();

			/* faster than vanilla tick rate */
			Sleep(10);
		}

		void patch_devmap_cheats()
		{
			game::dvar_s* sv_cheats = game::Dvar_FindVar("sv_cheats");
			game::remove_dvar_flags(sv_cheats, (0x10 | 0x40 | 0x18));
			game::Dvar_SetBool(sv_cheats, false);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			/* remove cheat flag from dvars, make these save */
			utils::memory::patch_bytes(0x7559ED, "\x01", 4); // aim_automelee_enabled
			utils::memory::patch_bytes(0x4A3921, "\x01", 4); // cg_fov
			utils::memory::patch_bytes(0x4A39C1, "\x01", 4); // cg_fovScale

			/* make sure name dvar saves */
			utils::memory::patch_bytes(0x591437, "\x03", 1);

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