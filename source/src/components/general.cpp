#include <std_include.hpp>

#include "callbacks.hpp"
#include "dvars.hpp"
#include "characters.hpp"

namespace components::general
{
	static game::dvar_s* pl_fixedBackspeed;
	static game::dvar_s* pl_enableKnifeLunge;
	static game::dvar_s* pl_enableMuleKick;
	static game::dvar_s* pl_maxTimeouts;
	static game::dvar_s* pl_drawFPS;
	static game::dvar_s* pl_muteCharacters;
	static game::dvar_s* pl_characterOverride;
	static game::dvar_s* pl_muteZombies;
	static game::dvar_s* pl_muteAlarms;

	namespace
	{
		bool on_player_vox([[maybe_unused]] game::SndStartAliasInfo* info)
		{
			return game::get_dvar_bool("pl_muteCharacters");
		}

		bool on_zombie_scream([[maybe_unused]] game::SndStartAliasInfo* info)
		{
			return game::get_dvar_bool("pl_muteZombies");
		}

		bool on_excavator_alarm([[maybe_unused]] game::SndStartAliasInfo* info)
		{
			return game::get_dvar_bool("pl_muteAlarms");
		}

		void register_syncs()
		{
			// fixed backspeed
			{
				dvars::register_sync<float>("player_backSpeedScale", []
				{
					return pl_fixedBackspeed->current.enabled
						&& game::get_game_type() == game::GAMETYPE_ZM ? 1.0f : 0.7f;
				});

				dvars::register_sync<float>("player_strafeSpeedScale", []
				{
					return pl_fixedBackspeed->current.enabled
						&& game::get_game_type() == game::GAMETYPE_ZM ? 1.0f : 0.8f;
				});
			}

			// r_noborder
			{
				dvars::register_sync<int>("vid_xpos", []
				{
					return 0;
				});

				dvars::register_sync<int>("vid_ypos", []
				{
					return 0;
				});
			}

			// knife lunge
			dvars::register_sync<bool>("aim_automelee_enabled", []
			{
				return pl_enableKnifeLunge->current.enabled;
			});

			// mule kick
			dvars::register_sync<bool>("scr_zm_extra_perk_all", []
			{
				return pl_enableMuleKick->current.enabled;
			});

			// cg_drawFPS
			dvars::register_sync<int>("cg_drawFPS", []
			{
				return pl_drawFPS->current.enabled
					|| game::get_game_type() == game::GAMETYPE_SP ? 1 : 0;
			});

			// coops timeout
			{
				dvars::register_sync<int>("sv_timeout", []
				{
					return pl_maxTimeouts->current.enabled ? 1800 : 30;
				});

				dvars::register_sync<float>("cl_timeout", []
				{
					return pl_maxTimeouts->current.enabled ? 3600.0f : 30.0f;
				});
			}
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			game::Dvar_RegisterBool("scr_zm_extra_perk_all", true, game::DVAR_ARCHIVE, "");

			pl_fixedBackspeed = game::Dvar_RegisterBool("pl_fixedBackspeed", true, game::DVAR_ARCHIVE, "");
			pl_enableKnifeLunge = game::Dvar_RegisterBool("pl_enableKnifeLunge", true, game::DVAR_ARCHIVE, "");
			pl_enableMuleKick = game::Dvar_RegisterBool("pl_enableMuleKick", true, game::DVAR_ARCHIVE, "");
			pl_maxTimeouts = game::Dvar_RegisterBool("pl_maxTimeouts", false, game::DVAR_ARCHIVE, "");
			pl_drawFPS = game::Dvar_RegisterBool("pl_drawFPS", false, game::DVAR_ARCHIVE, "");
			pl_muteCharacters = game::Dvar_RegisterBool("pl_muteCharacters", false, game::DVAR_ARCHIVE, "");
			pl_characterOverride = game::Dvar_RegisterString("pl_characterOverride", "None", game::DVAR_ARCHIVE, "");
			pl_muteZombies = game::Dvar_RegisterBool("pl_muteZombies", false, game::DVAR_ARCHIVE, "");
			pl_muteAlarms = game::Dvar_RegisterBool("pl_muteAlarms", false, game::DVAR_ARCHIVE, "");

			// player voice lines
			callbacks::on_sound_prefix("vox_plr_", on_player_vox);

			// zombie voice lines
			callbacks::on_sound("zmb_zombie_astronaut_loop", on_zombie_scream);
			callbacks::on_sound("zmb_director_light_hit", on_zombie_scream);
			callbacks::on_sound_prefix("zmb_vocals_", on_zombie_scream);
			callbacks::on_sound_prefix("vox_director_", on_zombie_scream);
			callbacks::on_sound_prefix("vox_romero_", on_zombie_scream);

			// excavator alarms
			callbacks::on_sound("evt_zone_alarm", on_excavator_alarm);
			callbacks::on_sound("evt_digger_rattles_random", on_excavator_alarm);

			register_syncs();
		}

		void register_settings() override
		{
			static auto* general = new settings::Category("General");
			settings::register_category(general);

			// dead ops arcade movement toggle
			{
				static auto* fixed_backspeed = new settings::Toggle(
					"Fixed Backspeed",

					"On the console versions of the game, your side-to-side and backwards movement speed is the same.\n"
					"However on PC, this is not the case unless you load up Dead Ops Arcade first.\n\n"
					"This option allows you to automatically set the backspeed values to match console.",

					"pl_fixedBackspeed"
				);
				settings::register_setting(fixed_backspeed, general);
			}

			// knife lunge toggle
			{
				static auto* knife_lunge = new settings::Toggle(
					"Enable Knife Lunge",

					"On PC, when plugging in a controller, lunging into enemies when knifing gets disabled.\n\n"
					"This option allows anyone to do it, as not everyone has a controller.",

					"pl_enableKnifeLunge"
				);
				settings::register_setting(knife_lunge, general);
			}

			// mule kick toggle
			{
				static auto* mule_kick = new settings::Toggle(
					"Enable Mule Kick",

					"When you play Black Ops in offline mode, it will not have Mule Kick on any map except Moon.\n"
					"Since Plutonium does not have an \"offline mode\" natively, this option lets you replicate that behavior.\n\n"
					"NOTE: This requires a map restart to take effect.",

					"pl_enableMuleKick"
				);
				settings::register_setting(mule_kick, general);
			}

			// r_noborder toggle
			{
				static auto* no_border = new settings::Toggle(
					"No Border (Recommended)",

					"Removes the window border so you don't have to play in fullscreen, which avoids crashes related to it.\n\n"
					"NOTE: This requires a game restart to take affect.",

					"r_noborder"
				);
				settings::register_setting(no_border, general);
			}

			// coops
			{
				static auto* max_timeouts = new settings::Toggle(
					"Max Coop Timeouts",

					"Modifies the seconds before a player disconnects from a coop game to the maximum values.\n\n"
					"NOTE: If you're going to enable this, ALL players in the game must also enable it.",

					"pl_maxTimeouts",
					settings::layout_type::FULL // avoid conflicting with the 25d button
				);
				settings::register_setting(max_timeouts, general);
			}

			// 25d fix
			{
				static auto* fade_button = new settings::Button(
					"Fix 25 Day Black Screen",
					"This button will allow you to fix a bug that occurs after 25 days,\n"
					"where the map fade-in overlays on top of the game.\n\n"
					"NOTE: You must click the button AFTER the black screen kicks in.",
					[] {
						game::command::execute("fade 0 0 0 0 0");
					},
					250.0f
				);
				settings::register_setting(fade_button, general);
			}

			// fix sound issues
			{
				static auto* sound_button = new settings::Button(
					"Restart Sound System",
					"Sometimes you can lose all game sound, this button serves as a way to fix it.",
					[] {
						game::command::execute("snd_restart_soft");
					},
					250.0f
				);
				settings::register_setting(sound_button, general);
			}

			// mouse stuff
			{
				static auto* mouse_sep = new settings::Separator("Mouse Options");
				settings::register_setting(mouse_sep, general);

				// polling rate fix
				{
					static auto* fix_mouse_lag = new settings::Toggle(
						"Polling Rate Fix",

						"Helps reduce hitches with aiming while using higher polling rates.\n\n"
						"NOTE: This requires a game restart to take affect.",

						"fix_mouse_lag"
					);
					settings::register_setting(fix_mouse_lag, general);
				}

				// raw input
				{
					static auto* raw_input = new settings::Toggle(
						"Raw Mouse Input",

						"Makes the game use raw, unprocessed data directly from your mouse sensor.\n"
						"This can result in more accurate aim, and even negate issues with drivers.\n\n"
						"NOTE: This requires a game restart to take affect.",

						"raw_input"
					);
					settings::register_setting(raw_input, general);
				}
			}

			// controller stuff
			{
				static auto* controller_sep = new settings::Separator("Controller Options");
				settings::register_setting(controller_sep, general);

				// aim assist
				{
					static auto* aim_assist = new settings::Toggle(
						"Aim Assist/Disable Dual Input",

						"Like on console, you will have aim assist in zombies, this allows you to turn that off.\n\n"
						"When disabled, dual input with keyboard/mouse and a controller will be enabled.",

						"cg_aimAssistEnabled"
					);
					settings::register_setting(aim_assist, general);
				}

				// vibration
				{
					static auto* rumble = new settings::Toggle(
						"Rumble/Vibration",
						"When you shoot or take damage, your controller will vibrate, this allows you to turn that off.",
						"gpad_rumble"
					);
					settings::register_setting(rumble, general);
				}
			}

			// characters
			{
				static auto* character_sep = new settings::Separator("Character Options");
				settings::register_setting(character_sep, general);

				// muting
				{
					static auto* mute_vox = new settings::Toggle(
						"Mute Voicelines",
						"",
						"pl_muteCharacters"
					);
					settings::register_setting(mute_vox, general);
				}

				// character override
				{
					static auto* character_override = new settings::Choice(
						"Character Override",

						"Allows you to pick your character.\n\n"
						"NOTE: Requires a map/fast restart to take full effect.",

						{
							"None",
							"Dempsey - JFK - Sarah Gellar",
							"Nikolai - McNamara - Robert Englund",
							"Takeo - Nixon - Danny Trejo",
							"Richtofen - Castro - Michael Rooker"
						},

						"pl_characterOverride",
						315.0f // this needs to be wide
					);
					settings::register_setting(character_override, general);
				}
			}

			{
				static auto* fps_sep = new settings::Separator("FPS Options");
				settings::register_setting(fps_sep, general);

				// fps toggle
				{
					static auto* draw_fps = new settings::Toggle(
						"FPS Counter",
						"Displays various in-game FPS information.",
						"pl_drawFPS"
					);
					settings::register_setting(draw_fps, general);
				}

				// max fps
				{
					static auto* max_fps = new settings::Slider(
						"Max FPS",

						"Allows you to cap your FPS to a specific value.\n"
						"NOTE: This slider is capped at legitimate bounds.",

						"com_maxfps"
					);

					// unlegit values are outside these bounds
					max_fps->min_ = 20;
					max_fps->max_ = 250;

					settings::register_setting(max_fps, general);
				}
			}

			{
				static auto* snd_sep = new settings::Separator("Sound Options");
				settings::register_setting(snd_sep, general);

				// zombie screams toggle
				{
					static auto* mute_zombies = new settings::Toggle(
						"Mute Zombie Screams",
						"",
						"pl_muteZombies"
					);
					settings::register_setting(mute_zombies, general);
				}

				// excavator alarm toggle
				{
					static auto* mute_alarms = new settings::Toggle(
						"Mute Excavator Alarms",
						"",
						"pl_muteAlarms"
					);
					settings::register_setting(mute_alarms, general);
				}
			}
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::general;
		}
	};
}

REGISTER_COMPONENT(components::general::component)
