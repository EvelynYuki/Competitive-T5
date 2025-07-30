#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>
#include <plugin.hpp>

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

			game::RegisterDvarInt("cg_gameTimerY", 5, 0, 720, DVAR_ARCHIVE,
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

			game::RegisterDvarInt("cg_roundTimerY", 30, 0, 720, DVAR_ARCHIVE,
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
			t5m::pluto()->logging()->info("Registering custom dvars.\n");

			game::RegisterDvarInt("cg_reverseLabels", 0, 0, 1, DVAR_ARCHIVE,
				"Reverse the labels of T5-Mod trackers.");

			game::RegisterDvarInt("cg_drawBoxError", 1, 0, 1, DVAR_ARCHIVE,
				"Draws the box error tracker.");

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

			game::RegisterDvarInt("cg_muteCharacters", 0, 0, 1, DVAR_ARCHIVE,
				"Mute character voicelines.");

			game::RegisterDvarInt("cg_muteZombies", 0, 0, 1, DVAR_ARCHIVE,
				"Mute zombie screams.");

			game::RegisterDvarInt("cg_muteExcavatorAlarms", 0, 0, 1, DVAR_ARCHIVE,
				"Mute the excavator alarms on Moon.");

			register_timer_dvars();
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
				game::RegisterDvarBool("scr_zm_extra_perk_all", value, DVAR_ARCHIVE, "");
				return;
			}

			if (dvar->current.enabled != value)
			{
				game::SetDvarBool(dvar, value);
			}
		}

		void dvar_update_thread()
		{
			// set fixed backspeed
			set_fixed_backspeed();

			// set always dempsey
			set_norandom_char();

			// set mule kick
			set_mule_kick();

			// faster than vanilla tick rate
			Sleep(10);
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			// custom t5m dvars
			t5m::pluto()->callbacks()->on_after_dvar_init(register_custom_dvars);

			// stuff that needs to be constantly updated
			t5m::scheduler::loop(dvar_update_thread, t5m::scheduler::async);
		}
	};
}

REGISTER_COMPONENT(dvars::component)