#include <std_include.hpp>

#include "general.hpp"
#include "dvars.hpp"
#include "characters.hpp"

namespace general
{
	namespace
	{
		void register_syncs()
		{
			// fixed backspeed
			{
				dvar_sync::register_sync<float>(
					game::player_backSpeedScale, []
					{
						return dvars::pl_fixedBackspeed->current.enabled ? 1.0f : 0.7f;
					}
				);

				dvar_sync::register_sync<float>(
					game::player_strafeSpeedScale, []
					{
						return dvars::pl_fixedBackspeed->current.enabled ? 1.0f : 0.8f;
					}
				);
			}

			// knife lunge
			dvar_sync::register_sync<bool>(
				game::aim_automelee_enabled, []
				{
					return dvars::pl_enableKnifeLunge->current.enabled;
				}
			);

			// mule kick
			dvar_sync::register_sync<bool>(
				game::Dvar_FindVar("scr_zm_extra_perk_all"), []
				{
					return dvars::pl_enableMuleKick->current.enabled;
				}
			);
		}
	}

	void register_settings()
	{
		// general
		static auto* general = new settings::Category("General");
		settings::register_category(general);

		// dead ops arcade movement toggle
		{
			static auto* fixed_backspeed = new settings::Toggle(
				"Fixed Backspeed",
				"On the console versions of the game, your left right and backwards movement speed is the same."
				"\nHowever on PC, this is not the case unless you load up Dead Ops Arcade first."
				"\n\nThis option allows you to automatically set the backspeed values to match console.",
				dvars::pl_fixedBackspeed
			);
			settings::register_setting(fixed_backspeed, general);
		}

		// knife lunge toggle
		{
			static auto* knife_lunge = new settings::Toggle(
				"Enable Knife Lunge",
				"On PC, when plugging in a controller, lunging into enemies when knifing is disabled."
				"\n\nThis option allows anyone to do it, as not everyone has a controller.",
				dvars::pl_enableKnifeLunge
			);
			settings::register_setting(knife_lunge, general);
		}

		// mule kick toggle
		{
			static auto* mule_kick = new settings::Toggle(
				"Enable Mule Kick",
				"When you are play Black Ops in offline mode, it will not have mule kick on any map except Moon."
				"\nSince Plutonium does not have an \"offline mode\" natively, this option restores that behavior."
				"\n\nNOTE: This requires a map restart to take effect.",
				dvars::pl_enableMuleKick
			);

			settings::register_setting(mule_kick, general);
		}

		// character override
		{
			static auto* character_override = new settings::Choice(
				"Character Override",
				"Allows you to pick your character."
				"\n\nNOTE: Requires a map restart to take full effect.",
				{
					"None",
					"Dempsey - JFK - Sarah Gellar",
					"Nikolai - McNamara - Robert Englund",
					"Takeo - Nixon - Danny Trejo",
					"Richtofen - Castro - Michael Rooker"
				},
				characters::pl_characterOverride,
				300.0f // this needs to be wide
			);
			settings::register_setting(character_override, general);
		}

		// max fps
		{

		}

		// fov
		{

		}

		// fov scale
		{

		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			game::Dvar_RegisterBool("scr_zm_extra_perk_all", true, game::DVAR_NOFLAG, "");
			register_syncs();
		}
	};
}

REGISTER_COMPONENT(general::component)
