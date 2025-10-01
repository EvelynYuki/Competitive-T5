#include <std_include.hpp>

#include <loader/component_loader.hpp>

#include "dvars.hpp"
#include "config.hpp"
#include <plugin.hpp>

#include <utils/memory.hpp>
#include <utils/string.hpp>

namespace dvars
{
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

	// general
	game::dvar_s* cg_fixedBackspeed;
	game::dvar_s* cg_enableKnifeLunge;
	game::dvar_s* cg_alwaysFirstCharacter;
	game::dvar_s* cg_enableMuleKick;
	game::dvar_s* cg_drawMenuBlur;

	game::dvar_s* cg_muteCharacters;
	game::dvar_s* cg_muteZombies;
	game::dvar_s* cg_muteExcavatorAlarms;

	std::vector<game::dvar_s*> config_dvars{};

	namespace
	{
		game::dvar_s* register_bool(
			const char* name,
			bool default_value,
			unsigned __int16 flags,
			const char* description
		)
		{
			auto* dvar = game::RegisterDvarBool(name, default_value, flags, description);
			dvar->type = game::DvarType::DVAR_TYPE_BOOL;
			config_dvars.push_back(dvar);
			return dvar;
		}

		game::dvar_s* register_float(
			const char* name,
			float value,
			float min,
			float max,
			unsigned __int16 flags,
			const char* description
		)
		{
			auto* dvar = game::RegisterDvarFloat(name, value, min, max, flags, description);
			dvar->type = game::DvarType::DVAR_TYPE_FLOAT;
			config_dvars.push_back(dvar);
			return dvar;
		}

		game::dvar_s* register_int(
			const char* name,
			int value,
			int min,
			int max,
			unsigned __int16 flags,
			const char* description
		)
		{
			auto* dvar = game::RegisterDvarInt(name, value, min, max, flags, description);
			dvar->type = game::DvarType::DVAR_TYPE_INT;
			config_dvars.push_back(dvar);
			return dvar;
		}

		void register_timer_dvars()
		{
			t5m::pluto()->logging()->info("Registering timer dvars.");

			cg_drawGameTimer = register_bool(
				"cg_drawGameTimer",
				true, DVAR_NOFLAG,
				"Draw an automatic game timer. (Solo Only)"
			);

			cg_drawGameTimerMS = register_bool(
				"cg_gameTimerDrawMS",
				true, DVAR_NOFLAG,
				"Draw the game timer milliseconds."
			);

			cg_gameTimerShadow = register_bool(
				"cg_gameTimerShadow",
				true, DVAR_NOFLAG,
				"Draw a text shadow behind the game timer."
			);

			cg_gameTimerFont = register_int(
				"cg_gameTimerFont",
				3,
				0, 6,
				DVAR_NOFLAG,
				"Font used for the game timer."
			);

			cg_gameTimerAnchor = register_int(
				"cg_gameTimerAnchor",
				AnchorType::LEFT,
				AnchorType::LEFT, AnchorType::RIGHT,
				DVAR_NOFLAG,
				"The direction that the game timer draws from."
			);

			cg_gameTimerScale = register_float(
				"cg_gameTimerScale",
				1.0f,
				0.5f, 2.0f,
				DVAR_NOFLAG,
				"The scale of the game timer."
			);

			cg_gameTimerX = register_float(
				"cg_gameTimerX",
				12.0f,
				0.0f, 1280.0f,
				DVAR_NOFLAG,
				"The X position of the game timer."
			);

			cg_gameTimerY = register_float(
				"cg_gameTimerY",
				60.0f,
				0.0f, 720.0f,
				DVAR_NOFLAG,
				"The Y position of the game timer."
			);

			cg_gameTimerColorR = register_float(
				"cg_gameTimerColorR",
				1.0f,
				0.0f, 1.0f,
				DVAR_NOFLAG,
				"Game timer red."
			);

			cg_gameTimerColorG = register_float(
				"cg_gameTimerColorG",
				1.0f,
				0.0f, 1.0f,
				DVAR_NOFLAG,
				"Game timer green."
			);

			cg_gameTimerColorB = register_float(
				"cg_gameTimerColorB",
				1.0f,
				0.0f, 1.0f,
				DVAR_NOFLAG,
				"Game timer blue."
			);

			t5m::pluto()->logging()->info("Registering round timer dvars.");

			cg_drawRoundTimer = register_bool(
				"cg_drawRoundTimer",
				true, DVAR_NOFLAG,
				"Draw an automatic round timer. Disabled on Moon."
			);

			cg_drawRoundTimerMS = register_bool(
				"cg_drawRoundTimerMS",
				true, DVAR_NOFLAG,
				"Draw the round timer milliseconds."
			);

			cg_pauseRoundTimer = register_bool(
				"cg_pauseRoundTimer",
				true, DVAR_NOFLAG,
				"Pause the round timer when the round ends for more relevant times."
			);

			cg_roundTimerShadow = register_bool(
				"cg_roundTimerShadow",
				true, DVAR_NOFLAG,
				"Draw a text shadow behind the round timer."
			);

			cg_roundTimerFont = register_int(
				"cg_roundTimerFont",
				3,
				0, 6,
				DVAR_NOFLAG,
				"Font used for the round timer."
			);

			cg_roundTimerAnchor = register_int(
				"cg_roundTimerAnchor",
				AnchorType::LEFT,
				AnchorType::LEFT, AnchorType::RIGHT,
				DVAR_NOFLAG,
				"Where the round timer starts drawing from."
			);

			cg_roundTimerScale = register_float(
				"cg_roundTimerScale",
				1.0f,
				0.5f, 2.0f,
				DVAR_NOFLAG,
				"The scale of the round timer."
			);

			cg_roundTimerX = register_float(
				"cg_roundTimerX",
				12.0f,
				0.0f, 1280.0f,
				DVAR_NOFLAG,
				"The X position of the round timer."
			);

			cg_roundTimerY = register_float(
				"cg_roundTimerY",
				105.0f,
				0.0f, 720.0f,
				DVAR_NOFLAG,
				"The Y position of the round timer."
			);

			cg_roundTimerColorR = register_float(
				"cg_roundTimerColorR",
				1.0f,
				0.0f, 1.0f,
				DVAR_NOFLAG,
				"Round timer red."
			);

			cg_roundTimerColorG = register_float(
				"cg_roundTimerColorG",
				0.0f,
				0.0f, 1.0f,
				DVAR_NOFLAG,
				"Round timer green."
			);

			cg_roundTimerColorB = register_float(
				"cg_roundTimerColorB",
				0.0f,
				0.0f, 1.0f,
				DVAR_NOFLAG,
				"Round timer blue."
			);
		}

		void register_feature_dvars()
		{
			t5m::pluto()->logging()->info("Registering feature dvars.");

			cg_reverseLabels = register_bool(
				"cg_reverseLabels",
				false, DVAR_NOFLAG,
				"Reverse the labels of T5-Mod trackers."
			);
			
			cg_drawBlackScreen = register_bool(
				"cg_drawBlackScreen",
				false, DVAR_NOFLAG,
				"Draw remaining time til the 25d black screen."
			);

			cg_drawReset = register_bool(
				"cg_drawReset",
				true, DVAR_NOFLAG,
				"Draw the current reset time estimate."
			);

			cg_drawBoxError = register_bool(
				"cg_drawBoxError",
				true, DVAR_NOFLAG,
				"Draw the box error tracker. (Credit: lveez)"
			);
			
			cg_drawClaymores = register_bool(
				"cg_drawClaymores",
				false, DVAR_NOFLAG,
				"Draw the current amount of claymores."
			);
			
			cg_drawGSpawn = register_bool(
				"cg_drawGSpawn",
				false, DVAR_NOFLAG,
				"Draw the entity count for the G_Spawn error."
			);

			cg_drawDropsGrabbed = register_bool(
				"cg_drawDropsGrabbed",
				false, DVAR_NOFLAG,
				"Draw amount of drops picked up on the current round."
			);

			cg_drawVelocity = register_bool(
				"cg_drawVelocity",
				false, DVAR_NOFLAG,
				"Draw the current and max velocity values."
			);

			cg_fixedBackspeed = register_bool(
				"cg_fixedBackspeed",
				true, DVAR_NOFLAG,
				"Fix backspeed to match console."
			);

			cg_enableKnifeLunge = register_bool(
				"cg_enableKnifeLunge",
				true, DVAR_NOFLAG,
				"Enable lunging when you knife."
			);

			cg_alwaysFirstCharacter = register_bool(
				"cg_alwaysFirstCharacter",
				false, DVAR_NOFLAG,
				"Set your character to the first one on every map. (Vanilla feature)"
			);

			cg_enableMuleKick = register_bool(
				"cg_enableMuleKick",
				true, DVAR_NOFLAG,
				"Toggle if mule kick should spawn on the next map restart."
			);

			cg_drawMenuBlur = register_bool(
				"cg_pauseMenuBlur",
				true, DVAR_NOFLAG,
				"Toggle drawing of the blur in menus, such as the pause menu."
			);

			cg_muteCharacters = register_bool(
				"cg_muteCharacters",
				false, DVAR_NOFLAG,
				"Mute character voicelines."
			);

			cg_muteZombies = register_bool(
				"cg_muteZombies",
				false, DVAR_NOFLAG,
				"Mute zombie screams."
			);

			cg_muteExcavatorAlarms = register_bool(
				"cg_muteExcavatorAlarms",
				false, DVAR_NOFLAG,
				"Mute the excavator alarms on Moon."
			);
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

		void set_knife_lunge()
		{
			auto* knife_lunge = aim_automelee_enabled;

			if (!knife_lunge)
			{
				return;
			}

			const auto value = cg_enableKnifeLunge->current.enabled;
			if (knife_lunge->current.enabled != value)
			{
				knife_lunge->current.enabled = value;
			}
		}

		void set_norandom_char()
		{
			static auto* no_random_char = game::Dvar_FindVar("zombiefive_norandomchar");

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
			static auto* extra_perk_all = game::Dvar_FindVar("scr_zm_extra_perk_all");

			if (extra_perk_all)
			{
				const auto current = cg_enableMuleKick->current.enabled;
				const char* value = current ? "1" : "0";
				game::SetDvarFromStringByNameFromSource(
					"scr_zm_extra_perk_all",
					value,
					game::DVAR_SOURCE_INTERNAL,
					0
				);
			}
		}

		void set_cg_drawpaused()
		{
			auto* draw_paused = cg_drawpaused;

			if (!draw_paused)
			{
				return;
			}

			const auto value = cg_drawMenuBlur->current.enabled;
			if (draw_paused->current.enabled != value)
			{
				draw_paused->current.enabled = value;
			}
		}

		void set_plutonium_dvars()
		{
			auto* flashScriptHashes = game::Dvar_FindVar("cg_flashScriptHashes");
			auto* drawIdentifier = game::Dvar_FindVar("cg_drawIdentifier");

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
			
			// prevent people from covering the identifier
			float offset_y = cg_debugInfoCornerOffset->current.vector[1];
			if (offset_y < 16)
			{
				const float x = cg_debugInfoCornerOffset->current.vector[0];
				game::Dvar_SetVec2(cg_debugInfoCornerOffset, x, 16.0);
			}
		}

		scheduler::evaluation update_dvars()
		{
			try
			{
				set_fixed_backspeed();
				set_knife_lunge();
				set_norandom_char();
				set_mule_kick();
				set_cg_drawpaused();
				set_plutonium_dvars();
			}
			catch (const std::exception& e)
			{
				std::string msg = "Exception in update_dvars: " + std::string(e.what());
				t5m::pluto()->logging()->error(msg);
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

			// theres certain dvars that need to be set
			// so we'll check and set them every second
			t5m::pluto()->scheduler()->every(
				update_dvars,
				1000,
				scheduler::thread::main
			);
		}
	};
}

REGISTER_COMPONENT(dvars::component)