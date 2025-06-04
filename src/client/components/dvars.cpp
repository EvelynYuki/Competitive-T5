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
			game::RegisterDvarInt("cg_reverseLabels", 0, 0, 1, DVAR_ARCHIVE,
				"Reverse the labels of T5-Mod debug info.");

			game::RegisterDvarInt("cg_drawIdentifier", 0, 0, 1, DVAR_ARCHIVE,
				"Draws unique game identifier for splice prevention.");

			game::RegisterDvarInt("cg_drawBoxError", 1, 0, 1, DVAR_ARCHIVE,
				"Draws the box error tracker.");

			game::RegisterDvarInt("cg_drawReset", 1, 0, 1, DVAR_ARCHIVE,
				"Draws current game reset info.");

			game::RegisterDvarInt("cg_drawGSpawn", 0, 0, 1, DVAR_ARCHIVE,
				"Draws the current amount of entities towards the G_Spawn error.");

			game::RegisterDvarInt("cg_drawClaymores", 0, 0, 1, DVAR_ARCHIVE,
				"Draws the current amount of claymores/betties on the map.");

			game::RegisterDvarInt("cg_drawFrameTime", 0, 0, 1, DVAR_ARCHIVE,
				"Draws current frame time for the 25 day black screen.");

			game::RegisterDvarInt("cg_drawTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draws an automatic game timer.");

			game::RegisterDvarString("cg_timerOrientation", "left", DVAR_ARCHIVE,
				"The draw orientation of the game timer.");

			game::RegisterDvarInt("cg_timerX", 5, 0, 1280, DVAR_ARCHIVE,
				"The X position of the game timer.");

			game::RegisterDvarInt("cg_timerY", 50, 0, 720, DVAR_ARCHIVE,
				"The Y position of the game timer.");

			game::RegisterDvarFloat("cg_timerScale", 1.0f, 0.85f, 2.0f, DVAR_ARCHIVE,
				"The scale of the game timer.");

			game::RegisterDvarInt("cg_drawRoundTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draw an automatic round timer. This gets disabled on Moon.");

			game::RegisterDvarString("cg_roundTimerOrientation", "left", DVAR_ARCHIVE,
				"The draw orientation of the round timer.");

			game::RegisterDvarInt("cg_roundTimerX", 5, 0, 1280, DVAR_ARCHIVE,
				"The X position of the round timer.");

			game::RegisterDvarInt("cg_roundTimerY", 75, 0, 720, DVAR_ARCHIVE,
				"The Y position of the round timer.");

			game::RegisterDvarFloat("cg_roundTimerScale", 1.0f, 0.85f, 2.0f, DVAR_ARCHIVE,
				"The scale of the round timer.");

			game::RegisterDvarInt("cg_fixedBackspeed", 1, 0, 1, DVAR_ARCHIVE,
				"Toggles fixed backspeed to match Xbox 360/PS3.");

			game::RegisterDvarInt("cg_alwaysDempsey", 0, 0, 1, DVAR_ARCHIVE,
				"Toggles setting your character to the first one on every map.");

			game::RegisterDvarInt("cg_trackSpecialRounds", 0, 0, 1, DVAR_ARCHIVE,
				"Tracks all special rounds in your current game.");
		}

		void protect_dvar(const char* dvar_name)
		{
			game::dvar_t* dvar = game::GetDvar(dvar_name);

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
			game::dvar_t* backSpeedScale =
				game::GetDvar("player_backSpeedScale");

			game::dvar_t* strafeSpeedScale =
				game::GetDvar("player_strafeSpeedScale");
			
			bool fixed_backspeed = game::GetDvarInt("cg_fixedBackspeed");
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

		void set_norandom_char()
		{
			int value = game::GetDvarInt("cg_alwaysDempsey");
			int current = game::GetDvarBool("zombiefive_norandomchar");

			if (current != value)
			{
				game::dvar_t* dvar = game::GetDvar("zombiefive_norandomchar");
				game::SetDvarBool(dvar, value);
			}
		}

		void fix_sv_cheats()
		{
			game::dvar_t* sv_cheats = game::GetDvar("sv_cheats");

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
			game::SetDvarString("sv_hostname", T5M_WINDOW_TITLE);

			/* remove sv_cheats read only flag */
			fix_sv_cheats();

			/* set fixed backspeed */
			set_fixed_backspeed();

			/* set always dempsey */
			set_norandom_char();

			/* faster than vanilla tick rate */
			Sleep(10);
		}

		void patch_devmap_cheats()
		{
			game::dvar_t* sv_cheats = game::GetDvar("sv_cheats");
			game::remove_dvar_flags(sv_cheats, (0x10 | 0x40 | 0x18));
			game::SetDvarBool(sv_cheats, false);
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