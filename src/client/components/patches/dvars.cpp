#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "components/scheduler.hpp"

#include <utils/memory.hpp>
#include <utils/string.hpp>

namespace dvars
{
	namespace
	{
		void register_timer_dvars()
		{
			game::RegisterDvarInt("cg_drawGameTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Draws an automatic game timer.");

			game::RegisterDvarInt("cg_gameTimerMs", 1, 0, 1, DVAR_ARCHIVE,
				"Draws the milliseconds with the game timer.");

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

			game::RegisterDvarInt("cg_roundTimerMs", 1, 0, 1, DVAR_ARCHIVE,
				"Draws the milliseconds with the round timer.");

			game::RegisterDvarInt("cg_pauseRoundTimer", 1, 0, 1, DVAR_ARCHIVE,
				"Pauses the round timer when the round ends for more relevant times.");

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
		}

		void register_custom_dvars()
		{
			game::RegisterDvarInt("cg_reverseLabels", 0, 0, 1, DVAR_ARCHIVE,
				"Reverse the labels of T5-Mod trackers.");

			game::RegisterDvarInt("cg_drawIdentifier", 0, 0, 1, DVAR_ARCHIVE,
				"Draws unique game identifier for splice prevention.");

			game::RegisterDvarInt("cg_drawBoxError", 1, 0, 1, DVAR_ARCHIVE,
				"Draws the box error tracker.");

			game::RegisterDvarInt("cg_drawReset", 1, 0, 1, DVAR_ARCHIVE,
				"Draws the current reset estimate.");

			game::RegisterDvarInt("cg_drawGSpawn", 0, 0, 1, DVAR_ARCHIVE,
				"Draws the current entities for the G_Spawn error.");

			game::RegisterDvarInt("cg_drawClaymores", 0, 0, 1, DVAR_ARCHIVE,
				"Draws the current amount of claymores/betties on the map.");

			game::RegisterDvarInt("cg_drawFrameTime", 0, 0, 1, DVAR_ARCHIVE,
				"Draws current frame time for the 25 day black screen.");

			game::RegisterDvarInt("cg_drawDropsGrabbed", 0, 0, 1, DVAR_ARCHIVE,
				"Draws the exact drops have been picked up on the current round.");

			game::RegisterDvarInt("cg_drawVelocity", 0, 0, 1, DVAR_ARCHIVE,
				"Draws the current velocity value.");

			game::RegisterDvarInt("cg_fixedBackspeed", 1, 0, 1, DVAR_ARCHIVE,
				"Changes the backspeed values to match console.");

			game::RegisterDvarInt("cg_alwaysFirstCharacter", 0, 0, 1, DVAR_ARCHIVE,
				"Toggles setting your character to the first one on every map.");

			game::RegisterDvarInt("cg_enableMuleKick", 1, 0, 1, DVAR_ARCHIVE,
				"Toggles mule kick.");

			game::RegisterDvarInt("cg_muteCharacterVoices", 0, 0, 1, DVAR_ARCHIVE,
				"Mute character voicelines.");

			game::RegisterDvarInt("cg_muteZombieScreams", 0, 0, 1, DVAR_ARCHIVE,
				"Mute zombie screams.");

			game::RegisterDvarInt("cg_muteExcavatorAlarms", 0, 0, 1, DVAR_ARCHIVE,
				"Mute the excavator alarms on Moon.");

			register_timer_dvars();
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
			
			const bool fixed_backspeed = game::GetDvarInt("cg_fixedBackspeed");
			const float back_speed_scale = fixed_backspeed ? 1 : 0.7f;
			const float strafe_speed_scale = fixed_backspeed ? 1 : 0.8f;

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
			const int value = game::GetDvarInt("cg_alwaysFirstCharacter");
			const int current = game::GetDvarBool("zombiefive_norandomchar");

			if (current != value)
			{
				game::dvar_s* dvar = game::GetDvar("zombiefive_norandomchar");
				game::SetDvarBool(dvar, value);
			}
		}

		void set_mule_kick()
		{
			const bool value = game::GetDvarInt("cg_enableMuleKick") == 1 ? true : false;
			game::dvar_s* dvar = game::GetDvar("scr_zm_extra_perk_all");

			// it doesnt exist due to being set in gsc
			if (!dvar)
			{
				game::RegisterDvarBool("scr_zm_extra_perk_all", value,
					DVAR_ARCHIVE, "");
				return;
			}

			if (dvar->current.enabled != value)
			{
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
			game::SetDvarString("sv_hostname", T5M_WATERMARK_FULL);

			// remove sv_cheats read only flag
			fix_sv_cheats();

			// set fixed backspeed
			set_fixed_backspeed();

			// set always dempsey
			set_norandom_char();

			// set mule kick
			set_mule_kick();

			// faster than vanilla tick rate
			Sleep(10);
		}

		void patch_devmap_cheats()
		{
			game::dvar_s* sv_cheats = game::GetDvar("sv_cheats");
			game::remove_dvar_flags(sv_cheats, 0x10 | 0x40 | 0x18);
			game::SetDvarBool(sv_cheats, false);
		}

		void(__cdecl* o_Dvar_SetVariant)(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source);
		void hk_Dvar_SetVariant(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source)
		{
			const char* dvar_name = dvar->name;
			bool is_fov = utils::string::compare(dvar_name, "cg_fov")
				|| utils::string::compare(dvar_name, "cg_fovScale");

			// when mapname is updated notify all components
			if (utils::string::compare(dvar_name, "mapname"))
			{
				component_loader::on_map_load(value.string);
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