#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>

#include "dvars.hpp"
#include "config.hpp"
#include <plugin.hpp>

#include <utils/memory.hpp>
#include <utils/string.hpp>

namespace dvars
{
	std::vector<game::dvar_s*> config_dvars;

	game::dvar_s* cg_drawGameTimer;
	game::dvar_s* cg_drawGameTimerMS;
	game::dvar_s* cg_gameTimerShadow;
	game::dvar_s* cg_gameTimerFont;
	game::dvar_s* cg_gameTimerAnchor;
	game::dvar_s* cg_gameTimerScale;
	game::dvar_s* cg_gameTimerX;
	game::dvar_s* cg_gameTimerY;
	game::dvar_s* cg_gameTimerColorR;
	game::dvar_s* cg_gameTimerColorG;
	game::dvar_s* cg_gameTimerColorB;

	game::dvar_s* cg_drawRoundTimer;
	game::dvar_s* cg_drawRoundTimerMS;
	game::dvar_s* cg_roundTimerShadow;
	game::dvar_s* cg_pauseRoundTimer;
	game::dvar_s* cg_roundTimerFont;
	game::dvar_s* cg_roundTimerAnchor;
	game::dvar_s* cg_roundTimerScale;
	game::dvar_s* cg_roundTimerX;
	game::dvar_s* cg_roundTimerY;
	game::dvar_s* cg_roundTimerColorR;
	game::dvar_s* cg_roundTimerColorG;
	game::dvar_s* cg_roundTimerColorB;

	game::dvar_s* cg_reverseLabels;
	game::dvar_s* cg_drawBlackScreen;
	game::dvar_s* cg_drawReset;
	game::dvar_s* cg_drawBoxError;
	game::dvar_s* cg_drawDropsGrabbed;
	game::dvar_s* cg_drawGSpawn;
	game::dvar_s* cg_drawClaymores;
	game::dvar_s* cg_drawVelocity;

	game::dvar_s* cg_fixedBackspeed;
	game::dvar_s* cg_alwaysFirstCharacter;
	game::dvar_s* cg_enableMuleKick;
	game::dvar_s* cg_muteCharacters;
	game::dvar_s* cg_muteZombies;
	game::dvar_s* cg_muteExcavatorAlarms;

	namespace
	{
		game::dvar_s* register_bool(const char* name, bool default_value, int flags, const char* description)
		{
			auto* dvar = game::RegisterDvarBool(name, default_value, flags, description);
			config_dvars.push_back(dvar);
			return dvar;
		}

		game::dvar_s* register_float(const char* name, float value, float min, float max, int flags, const char* description)
		{
			auto* dvar = game::RegisterDvarFloat(name, value, min, max, flags, description);
			config_dvars.push_back(dvar);
			return dvar;
		}

		game::dvar_s* register_string(const char* name, const char* value, int flags, const char* description)
		{
			auto* dvar = game::RegisterDvarString(name, value, flags, description);
			config_dvars.push_back(dvar);
			return dvar;
		}

		void register_timer_dvars()
		{
			t5m::pluto()->logging()->info("Registering game timer dvars.");

			cg_drawGameTimer = register_bool(
				"cg_drawGameTimer",
				true, DVAR_ARCHIVE,
				"Draw an automatic game timer. (Solo Only)"
			);

			cg_drawGameTimerMS = register_bool(
				"cg_gameTimerDrawMS",
				true, DVAR_ARCHIVE,
				"Draw the game timer milliseconds."
			);

			cg_gameTimerShadow = register_bool(
				"cg_gameTimerShadow",
				true, DVAR_ARCHIVE,
				"Draw a text shadow behind the game timer."
			);

			cg_gameTimerFont = register_string(
				"cg_gameTimerFont",
				"Large", DVAR_ARCHIVE,
				"Font used for the game timer."
			);

			cg_gameTimerAnchor = register_string(
				"cg_gameTimerAnchor",
				"Left", DVAR_ARCHIVE,
				"The direction that the game timer draws from."
			);

			cg_gameTimerScale = register_float(
				"cg_gameTimerScale",
				1.0f, 0.5f, 2.0f, DVAR_ARCHIVE,
				"The scale of the game timer."
			);

			cg_gameTimerX = register_float(
				"cg_gameTimerX",
				12.0f, 0.0f, 1280.0f, DVAR_ARCHIVE,
				"The X position of the game timer."
			);

			cg_gameTimerY = register_float(
				"cg_gameTimerY",
				60.0f, 0.0f, 720.0f, DVAR_ARCHIVE,
				"The Y position of the game timer."
			);

			cg_gameTimerColorR = register_float(
				"cg_gameTimerColorR",
				1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Game timer red."
			);

			cg_gameTimerColorG = register_float(
				"cg_gameTimerColorG",
				1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Game timer green."
			);

			cg_gameTimerColorB = register_float(
				"cg_gameTimerColorB",
				1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Game timer blue."
			);

			t5m::pluto()->logging()->info("Registering round timer dvars.");

			cg_drawRoundTimer = register_bool(
				"cg_drawRoundTimer",
				true, DVAR_ARCHIVE,
				"Draw an automatic round timer. Disabled on Moon."
			);

			cg_drawRoundTimerMS = register_bool(
				"cg_drawRoundTimerMS",
				true, DVAR_ARCHIVE,
				"Draw the round timer milliseconds."
			);

			cg_pauseRoundTimer = register_bool(
				"cg_pauseRoundTimer",
				true, DVAR_ARCHIVE,
				"Pause the round timer when the round ends for more relevant times."
			);

			cg_roundTimerShadow = register_bool(
				"cg_roundTimerShadow",
				true, DVAR_ARCHIVE,
				"Draw a text shadow behind the round timer."
			);

			cg_roundTimerFont = register_string(
				"cg_roundTimerFont",
				"Large", DVAR_ARCHIVE,
				"Font used for the round timer."
			);

			cg_roundTimerAnchor = register_string(
				"cg_roundTimerAnchor",
				"Left", DVAR_ARCHIVE,
				"Where the round timer starts drawing from."
			);

			cg_roundTimerScale = register_float(
				"cg_roundTimerScale",
				1.0f, 0.5f, 2.0f, DVAR_ARCHIVE,
				"The scale of the round timer."
			);

			cg_roundTimerX = register_float(
				"cg_roundTimerX",
				12.0f, 0.0f, 1280.0f, DVAR_ARCHIVE,
				"The X position of the round timer."
			);

			cg_roundTimerY = register_float(
				"cg_roundTimerY",
				105.0f, 0.0f, 720.0f, DVAR_ARCHIVE,
				"The Y position of the round timer."
			);

			cg_roundTimerColorR = register_float(
				"cg_roundTimerColorR",
				1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Round timer red."
			);

			cg_roundTimerColorG = register_float(
				"cg_roundTimerColorG",
				0.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Round timer green."
			);

			cg_roundTimerColorB = register_float(
				"cg_roundTimerColorB",
				0.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
				"Round timer blue."
			);
		}

		void register_feature_dvars()
		{
			t5m::pluto()->logging()->info("Registering feature dvars.");

			cg_reverseLabels = register_bool(
				"cg_reverseLabels",
				false, DVAR_ARCHIVE,
				"Reverse the labels of T5-Mod trackers."
			);
			
			cg_drawBlackScreen = register_bool(
				"cg_drawBlackScreen",
				false, DVAR_ARCHIVE,
				"Draw remaining time til the 25d black screen."
			);

			cg_drawReset = register_bool(
				"cg_drawReset",
				true, DVAR_ARCHIVE,
				"Draw the current reset time estimate."
			);

			cg_drawBoxError = register_bool(
				"cg_drawBoxError",
				true, DVAR_ARCHIVE,
				"Draw the box error tracker. (Credit: lveez)"
			);
			
			cg_drawClaymores = register_bool(
				"cg_drawClaymores",
				false, DVAR_ARCHIVE,
				"Draw the current amount of claymores."
			);
			
			cg_drawGSpawn = register_bool(
				"cg_drawGSpawn",
				false, DVAR_ARCHIVE,
				"Draw the entity count for the G_Spawn error."
			);

			cg_drawDropsGrabbed = register_bool(
				"cg_drawDropsGrabbed",
				false, DVAR_ARCHIVE,
				"Draw amount of drops picked up on the current round."
			);

			cg_drawVelocity = register_bool(
				"cg_drawVelocity",
				false, DVAR_ARCHIVE,
				"Draw the current and max velocity values."
			);

			cg_fixedBackspeed = register_bool(
				"cg_fixedBackspeed",
				true, DVAR_ARCHIVE,
				"Fix backspeed to match console."
			);

			cg_alwaysFirstCharacter = register_bool(
				"cg_alwaysFirstCharacter",
				false, DVAR_ARCHIVE,
				"Set your character to the first one on every map. (Vanilla feature)"
			);

			cg_enableMuleKick = register_bool(
				"cg_enableMuleKick",
				true, DVAR_ARCHIVE,
				"Toggle if mule kick should spawn on the next map restart."
			);

			cg_muteCharacters = register_bool(
				"cg_muteCharacters",
				false, DVAR_ARCHIVE,
				"Mute character voicelines."
			);

			cg_muteZombies = register_bool(
				"cg_muteZombies",
				false, DVAR_ARCHIVE,
				"Mute zombie screams."
			);

			cg_muteExcavatorAlarms = register_bool(
				"cg_muteExcavatorAlarms",
				false, DVAR_ARCHIVE,
				"Mute the excavator alarms on Moon."
			);

			// make aim_automelee_enabled save
			utils::memory::patch_bytes(0x7559ED, "\x01", 4);
		}

		void set_fixed_backspeed()
		{
			auto* backSpeedScale = player_backSpeedScale;
			auto* strafeSpeedScale = player_strafeSpeedScale;
			const auto fixed_backspeed = cg_fixedBackspeed->current.enabled;

			if (backSpeedScale)
			{
				backSpeedScale->current.value = fixed_backspeed ? 1 : 0.7f;
			}

			if (strafeSpeedScale)
			{
				strafeSpeedScale->current.value = fixed_backspeed ? 1 : 0.8f;
			}
		}

		void set_norandom_char()
		{
			auto* no_random_char = game::GetDvar("zombiefive_norandomchar");

			if (!no_random_char)
			{
				return;
			}

			const auto value = cg_alwaysFirstCharacter->current.enabled;
			if (no_random_char->current.enabled != value)
			{
				no_random_char->current.enabled = value;
			}
		}

		void set_mule_kick()
		{
			const bool value = cg_enableMuleKick->current.enabled;
			auto* extra_perk_all = game::GetDvar("scr_zm_extra_perk_all");

			// it doesnt exist due to being set in gsc
			if (!extra_perk_all)
			{
				register_bool("scr_zm_extra_perk_all", value, DVAR_ARCHIVE, "");
				return;
			}

			if (extra_perk_all->current.enabled != value)
			{
				game::SetDvarBool(extra_perk_all, value);
			}
		}

		void set_plutonium_dvars()
		{
			auto* flashScriptHashes = game::GetDvar("cg_flashScriptHashes");
			auto* drawIdentifier = game::GetDvar("cg_drawIdentifier");

			// patch prevention
			if (flashScriptHashes && flashScriptHashes->current.integer != 1)
			{
				flashScriptHashes->current.integer = 1;
			}

			// splice prevention
			if (drawIdentifier && drawIdentifier->current.integer != 1)
			{
				drawIdentifier->current.integer = 1;
			}
		}

		scheduler::evaluation update_dvars()
		{
			try
			{
				set_fixed_backspeed();
				set_norandom_char();
				set_mule_kick();
				set_plutonium_dvars();
			}
			catch (const std::exception& e)
			{
				std::string msg = "Exception in update_dvars: " + std::string(e.what());
				t5m::pluto()->logging()->error(msg);
			}
			catch (...)
			{
				t5m::pluto()->logging()->error("Unknown exception in update_dvars.");
			}

			return scheduler::reschedule;
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			// custom t5m dvars
			t5m::pluto()->callbacks()->on_after_dvar_init([]()
			{
				register_feature_dvars();
				register_timer_dvars();
				config::init();
			});

			t5m::pluto()->scheduler()->every(
				update_dvars,
				1000, // every 1s
				scheduler::thread::game
			);
		}
	};
}

REGISTER_COMPONENT(dvars::component)