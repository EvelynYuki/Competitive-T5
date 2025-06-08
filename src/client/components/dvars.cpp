#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"
#include "box_tracker.hpp"

#include <utils/memory.hpp>
#include <utils/string.hpp>

namespace dvars
{
	namespace
	{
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

			game::RegisterDvarInt("cg_drawGameTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draws an automatic game timer.");

			game::RegisterDvarInt("cg_gameTimerShadow", 1, 0, 1, DVAR_ARCHIVE,
				"Draws a text shadow behind the game timer.");

			game::RegisterDvarString("cg_gameTimerFont", "Large Debug", DVAR_ARCHIVE,
				"The font used for the game timer.");

			game::RegisterDvarString("cg_gameTimerAnchor", "Left", DVAR_ARCHIVE,
				"Where the game timer starts drawing from.");

			game::RegisterDvarFloat("cg_gameTimerScale", 1.0f, 0.5f, 2.0f, DVAR_ARCHIVE,
				"The scale of the game timer.");

			game::RegisterDvarInt("cg_gameTimerX", 5, 0, 1280, DVAR_ARCHIVE,
				"The X position of the game timer.");

			game::RegisterDvarInt("cg_gameTimerY", 50, 0, 720, DVAR_ARCHIVE,
				"The Y position of the game timer.");

			game::RegisterDvarFloat("cg_gameTimerColorR", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Game timer red.");

			game::RegisterDvarFloat("cg_gameTimerColorG", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Game timer green.");

			game::RegisterDvarFloat("cg_gameTimerColorB", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Game timer blue.");

			game::RegisterDvarInt("cg_drawRoundTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draw an automatic round timer. Disabled on Moon.");

			game::RegisterDvarInt("cg_roundTimerShadow", 1, 0, 1, DVAR_ARCHIVE,
				"Draws a text shadow behind the round timer.");

			game::RegisterDvarString("cg_roundTimerFont", "Large Debug", DVAR_ARCHIVE,
				"The font used for the round timer.");

			game::RegisterDvarString("cg_roundTimerAnchor", "Left", DVAR_ARCHIVE,
				"Where the round timer starts drawing from.");

			game::RegisterDvarFloat("cg_roundTimerScale", 1.0f, 0.5f, 2.0f, DVAR_ARCHIVE,
				"The scale of the round timer.");

			game::RegisterDvarInt("cg_roundTimerX", 5, 0, 1280, DVAR_ARCHIVE,
				"The X position of the round timer.");

			game::RegisterDvarInt("cg_roundTimerY", 75, 0, 720, DVAR_ARCHIVE,
				"The Y position of the round timer.");

			game::RegisterDvarFloat("cg_roundTimerColorR", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Round timer red.");

			game::RegisterDvarFloat("cg_roundTimerColorG", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Round timer green.");

			game::RegisterDvarFloat("cg_roundTimerColorB", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Round timer blue.");

			game::RegisterDvarInt("cg_fixedBackspeed", 1, 0, 1, DVAR_ARCHIVE,
				"Changes the backspeed values to match console.");

			game::RegisterDvarInt("cg_alwaysDempsey", 0, 0, 1, DVAR_ARCHIVE,
				"Toggles setting your character to the first one on every map.");

			game::RegisterDvarInt("cg_trackSpecialRounds", 0, 0, 1, DVAR_ARCHIVE,
				"Tracks all special rounds in your current game.");

			// box tracker dvars
			game::RegisterDvarInt("cg_drawBoxTracker", 0, 0, 1, DVAR_ARCHIVE,
				"Draw an automatic box average tracker.");

			game::RegisterDvarInt("cg_drawCurrentHits", 0, 0, 1, DVAR_ARCHIVE,
				"Draw the total hits on the current box, resets when the box moves.");

			game::RegisterDvarInt("cg_boxTrackerX", 5, 0, 1280, DVAR_ARCHIVE,
				"The X position of the box tracker.");

			game::RegisterDvarInt("cg_boxTrackerY", 5, 0, 1280, DVAR_ARCHIVE,
				"The Y position of the box tracker.");

			game::RegisterDvarFloat("cg_boxTrackerScale", 1.0f, 0.5f, 2.0f, DVAR_ARCHIVE,
				"The scale of the box tracker.");

			game::RegisterDvarFloat("cg_boxTrackerColorR", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Box tracker red.");

			game::RegisterDvarFloat("cg_boxTrackerColorG", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Box tracker red.");

			game::RegisterDvarFloat("cg_boxTrackerColorB", 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Box tracker red.");

			game::RegisterDvarInt("cg_boxTrackerShadow", 1, 0, 1, DVAR_ARCHIVE,
				"Draws a text shadow behind the box tracker.");

			game::RegisterDvarString("cg_boxTrackerFont", "Large Debug", DVAR_ARCHIVE,
				"The font used for the box tracker.");

			// mirror world
			game::RegisterDvarInt("r_mirrorWorld", 0, 0, 1, DVAR_ARCHIVE, 
				"Inverts the game, creating a mirrored world effect."
				"\n- Will only take effect upon a game restart."
				"\n- Originally done by Plutonium as an April Fools joke."
			);
		}

		void protect_dvar(const char* dvar_name)
		{
			game::dvar_s* dvar = game::GetDvar(dvar_name);

			// somehow this can be reached
			if (!dvar)
			{
				return;
			}

			game::add_dvar_flags(dvar, DVAR_CHEAT);
		}

		void protect_vanilla_dvars()
		{
			// no printing of god mode, demigod, etc.
			protect_dvar("cl_noprint");

			// toggle for AI entity spawning
			protect_dvar("ai_disableSpawn");

			// damage indicator time
			protect_dvar("cg_hudDamageIconTime");

			// developer debugging scripts
			protect_dvar("developer_script");

			// client tick rate
			protect_dvar("timescale");

			// client player speed
			protect_dvar("g_speed");

			// bleedout fov mechanic
			protect_dvar("g_banzai_player_fov_buffer");
		}

		void set_fixed_backspeed()
		{
			game::dvar_s* backSpeedScale =
				game::GetDvar("player_backSpeedScale");

			game::dvar_s* strafeSpeedScale =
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
				game::dvar_s* dvar = game::GetDvar("zombiefive_norandomchar");
				game::SetDvarBool(dvar, value);
			}
		}

		void fix_sv_cheats()
		{
			game::dvar_s* sv_cheats = game::GetDvar("sv_cheats");

			if (!sv_cheats)
			{
				return;
			}

			// does it have read only?
			if (sv_cheats->flags & DVAR_ROM)
			{
				game::remove_dvar_flags(sv_cheats, DVAR_ROM);
			}
		}

		void dvar_update_thread()
		{
			// watermark the scoreboard
			game::SetDvarString("sv_hostname", T5M_WINDOW_TITLE);

			// remove sv_cheats read only flag
			fix_sv_cheats();

			// set fixed backspeed
			set_fixed_backspeed();

			// set always dempsey
			set_norandom_char();

			// faster than vanilla tick rate
			Sleep(10);
		}

		void patch_devmap_cheats()
		{
			game::dvar_s* sv_cheats = game::GetDvar("sv_cheats");
			game::remove_dvar_flags(sv_cheats, (0x10 | 0x40 | 0x18));
			game::SetDvarBool(sv_cheats, false);
		}

		void(__cdecl* o_Dvar_SetVariant)(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source);
		void hk_Dvar_SetVariant(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source)
		{
			const char* dvar_name = dvar->name;
			bool is_fov = utils::string::compare(dvar_name, "cg_fov")
				|| utils::string::compare(dvar_name, "cg_fovScale");

			// when mapname is updated we notify the box tracker
			if (utils::string::compare(dvar_name, "mapname"))
			{
				game::Com_Printf(1, "mapname dvar updated to %s\n", value.string);
				component_loader::level_load(value.string);
			}

			// prevent fov resetting via gsc
			if (is_fov && source != game::DVAR_SOURCE_EXTERNAL)
			{
				return;
			}

			o_Dvar_SetVariant(dvar, value, source);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// prevent certain dvars from being set via the game
			o_Dvar_SetVariant = reinterpret_cast<decltype(o_Dvar_SetVariant)>(
				Detours::X86::DetourFunction(0x861DE0, (uintptr_t)&hk_Dvar_SetVariant)
			);

			// remove cheat flag from dvars, make these save
			utils::memory::patch_bytes(0x7559ED, "\x01", 4); // aim_automelee_enabled
			utils::memory::patch_bytes(0x4A3921, "\x01", 4); // cg_fov
			utils::memory::patch_bytes(0x4A39C1, "\x01", 4); // cg_fovScale

			// make sure name dvar saves
			utils::memory::patch_bytes(0x591437, "\x03", 1);

			// custom t5m dvars
			register_custom_dvars();

			// stuff that needs to be constantly updated
			scheduler::loop(dvar_update_thread, scheduler::async);

			// prevents sv_cheats from being set on map load
			utils::memory::patch_call(0x87C798, reinterpret_cast<unsigned int>(patch_devmap_cheats));
		}

		void post_load() override
		{
			// when vanilla dvars are registered
			protect_vanilla_dvars();
		}
	};
}

REGISTER_COMPONENT(dvars::component)