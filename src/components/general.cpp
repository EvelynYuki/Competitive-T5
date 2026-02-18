#include <std_include.hpp>

#include "general.hpp"
#include "dvars.hpp"
#include "characters.hpp"

namespace general
{
	static game::dvar_s* pl_drawFPS;
	static game::dvar_s* pl_debugInfoX;
	static game::dvar_s* pl_debugInfoY;

	static game::dvar_s* pl_fixedBackspeed;
	static game::dvar_s* pl_enableKnifeLunge;
	static game::dvar_s* pl_enableMuleKick;

	namespace
	{
		void register_syncs()
		{
			// fixed backspeed
			{
				dvar_sync::register_sync<float>(
					game::player_backSpeedScale, []
					{
						return pl_fixedBackspeed->current.enabled ? 1.0f : 0.7f;
					}
				);

				dvar_sync::register_sync<float>(
					game::player_strafeSpeedScale, []
					{
						return pl_fixedBackspeed->current.enabled ? 1.0f : 0.8f;
					}
				);
			}

			// knife lunge
			dvar_sync::register_sync<bool>(
				game::aim_automelee_enabled, []
				{
					return pl_enableKnifeLunge->current.enabled;
				}
			);

			// mule kick
			dvar_sync::register_sync<bool>(
				game::Dvar_FindVar("scr_zm_extra_perk_all"), []
				{
					return pl_enableMuleKick->current.enabled;
				}
			);

			// cg_drawFPS
			dvar_sync::register_sync<int>(
				game::cg_drawFPS, []
				{
					return pl_drawFPS->current.enabled ? 1 : 0;
				}
			);

			// cg_debugInfoCornerOffset
			dvar_sync::register_sync<game::vec2_t>(
				game::cg_debugInfoCornerOffset, []
				{
					const auto x = game::get_dvar_float("pl_debugInfoX");
					const auto y = game::get_dvar_float("pl_debugInfoY");
					return game::vec2_t{ x, y };
				}
			);
		}
	}

	void register_settings()
	{
		static auto* general = new settings::Category("General");
		settings::register_category(general);

		// dead ops arcade movement toggle
		{
			pl_fixedBackspeed = game::Dvar_RegisterBool("pl_fixedBackspeed", true, game::DVAR_ARCHIVE, "");

			static auto* fixed_backspeed = new settings::Toggle(
				"Fixed Backspeed",
				"On the console versions of the game, your left right and backwards movement speed is the same."
				"\nHowever on PC, this is not the case unless you load up Dead Ops Arcade first."
				"\n\nThis option allows you to automatically set the backspeed values to match console.",
				pl_fixedBackspeed
			);

			settings::register_setting(fixed_backspeed, general);
		}

		// knife lunge toggle
		{
			pl_enableKnifeLunge = game::Dvar_RegisterBool("pl_enableKnifeLunge", true, game::DVAR_ARCHIVE, "");

			static auto* knife_lunge = new settings::Toggle(
				"Enable Knife Lunge",
				"On PC, when plugging in a controller, lunging into enemies when knifing is disabled."
				"\n\nThis option allows anyone to do it, as not everyone has a controller.",
				pl_enableKnifeLunge
			);

			settings::register_setting(knife_lunge, general);
		}

		// mule kick toggle
		{
			pl_enableMuleKick = game::Dvar_RegisterBool("pl_enableMuleKick", true, game::DVAR_ARCHIVE, "");

			static auto* mule_kick = new settings::Toggle(
				"Enable Mule Kick",
				"When you are play Black Ops in offline mode, it will not have mule kick on any map except Moon."
				"\nSince Plutonium does not have an \"offline mode\" natively, this option restores that behavior."
				"\n\nNOTE: This requires a map restart to take effect.",
				pl_enableMuleKick
			);

			settings::register_setting(mule_kick, general);
		}

		static auto* character_sep = new settings::Separator("Character Options");
		settings::register_setting(character_sep, general);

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

		static auto* fov_sep = new settings::Separator("FOV Options");
		settings::register_setting(fov_sep, general);

		// fov
		{
			static auto* base_fov = new settings::PreciseSlider(
				"Base FOV",
				"Changes the base field of view.",
				game::cg_fov,
				1.0f,
				2.0f
			);
			settings::register_setting(base_fov, general);
		}

		// fov scale
		{
			static auto* base_fov_scale = new settings::PreciseSlider(
				"Base FOV Scale",
				"Changes the base field of view scale.",
				game::cg_fovScale,
				0.1f,
				0.2f
			);
			settings::register_setting(base_fov_scale, general);
		}

		// view model fov
		{
			static auto* view_model_fov = new settings::PreciseSlider(
				"View Model FOV",
				"Changes the field of view that affects the view model.",
				game::cg_fov_default,
				1.0f,
				2.0f
			);
			settings::register_setting(view_model_fov, general);
		}

		static auto* fps_sep = new settings::Separator("FPS Options");
		settings::register_setting(fps_sep, general);

		// fps toggle
		{
			pl_drawFPS = game::Dvar_RegisterBool("pl_drawFPS", false, game::DVAR_ARCHIVE, "");

			static auto* draw_fps = new settings::Toggle(
				"FPS Counter",
				"Displays various in-game FPS information.",
				pl_drawFPS
			);
			settings::register_setting(draw_fps, general);
		}

		// max fps
		{
			// unlegit values are outside these bounds
			game::com_maxfps->limits.integer.min = 20;
			game::com_maxfps->limits.integer.max = 250;

			static auto* max_fps = new settings::Slider(
				"Max FPS",
				"Allows you to cap your FPS to a specific value."
				"\nNOTE: This slider is capped at 20 and 250, as anything outside of those bounds are not legitimate.",
				game::com_maxfps
			);
			settings::register_setting(max_fps, general);
		}

		static auto* debug_info_sep = new settings::Separator("Debug Info Options");
		settings::register_setting(debug_info_sep, general);

		// debug info labels
		{
			static auto* info_labels = new settings::Toggle(
				"Debug Info Labels",
				"Allows for toggling of labels from cg_drawFPS, cg_drawReset, etc.",
				game::cg_drawFPSLabels
			);
			settings::register_setting(info_labels, general);
		}

		// debug info position
		{
			pl_debugInfoX = game::Dvar_RegisterFloat("pl_debugInfoX", 0.0f, -200.0f, 640.0f, game::DVAR_ARCHIVE, "");
			pl_debugInfoY = game::Dvar_RegisterFloat("pl_debugInfoY", 16.0f, 16.0f, 640.0f, game::DVAR_ARCHIVE, "");

			static auto* debug_info_x = new settings::PreciseSlider(
				"Debug Info X Position", "",
				pl_debugInfoX
			);
			settings::register_setting(debug_info_x, general);

			static auto* debug_info_y = new settings::PreciseSlider(
				"Debug Info Y Position", "",
				pl_debugInfoY
			);
			settings::register_setting(debug_info_y, general);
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
