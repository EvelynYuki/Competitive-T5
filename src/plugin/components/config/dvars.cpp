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
	timer_dvars game_timer;
	timer_dvars round_timer;
	game::dvar_s* cg_pauseRoundTimer;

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

	void timer_dvars::register_all(const char* prefix, const char* desc_suffix, const float default_y)
	{
		name = prefix;

		draw = game::RegisterDvarBool(
			(std::string(prefix) + "Draw").c_str(),
			true, DVAR_ARCHIVE,
			("Draw " + std::string(desc_suffix)).c_str()
		);

		draw_ms = game::RegisterDvarBool(
			(std::string(prefix) + "MS").c_str(),
			true, DVAR_ARCHIVE,
			("Draw milliseconds with the " + std::string(desc_suffix)).c_str()
		);

		shadow = game::RegisterDvarBool(
			(std::string(prefix) + "Shadow").c_str(),
			true, DVAR_ARCHIVE,
			("Draw a text shadow behind the " + std::string(desc_suffix)).c_str()
		);

		font = game::RegisterDvarString(
			(std::string(prefix) + "Font").c_str(),
			"Large Debug", DVAR_ARCHIVE,
			("The font used for the " + std::string(desc_suffix)).c_str()
		);

		anchor = game::RegisterDvarString(
			(std::string(prefix) + "Anchor").c_str(),
			"Left", DVAR_ARCHIVE,
			("The direction the " + std::string(desc_suffix) + " starts drawing from.").c_str()
		);

		scale = game::RegisterDvarFloat(
			(std::string(prefix) + "Scale").c_str(),
			1.0f, 0.5f, 2.0f, DVAR_ARCHIVE,
			("The scale of the " + std::string(desc_suffix)).c_str()
		);

		x = game::RegisterDvarFloat(
			(std::string(prefix) + "X").c_str(),
			12.0f, 0.0f, 1280.0f, DVAR_ARCHIVE,
			("The X position of the " + std::string(desc_suffix)).c_str()
		);

		y = game::RegisterDvarFloat(
			(std::string(prefix) + "Y").c_str(),
			default_y, 0.0f, 720.0f, DVAR_ARCHIVE,
			("The Y position of the " + std::string(desc_suffix)).c_str()
		);

		color_r = game::RegisterDvarFloat(
			(std::string(prefix) + "ColorR").c_str(), 1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
			(std::string(desc_suffix) + " red.").c_str());

		color_g = game::RegisterDvarFloat(
			(std::string(prefix) + "ColorG").c_str(),
			1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
			(std::string(desc_suffix) + " green.").c_str()
		);

		color_b = game::RegisterDvarFloat(
			(std::string(prefix) + "ColorB").c_str(),
			1.0f, 0.0f, 1.0f, DVAR_ARCHIVE,
			(std::string(desc_suffix) + " blue.").c_str()
		);
	}

	namespace
	{
		void register_timer_dvars()
		{
			game_timer.register_all("cg_gameTimer", "game timer", 55.0f);
			round_timer.register_all("cg_roundTimer", "round timer", 80.0f);

			cg_pauseRoundTimer = game::RegisterDvarBool(
				"cg_pauseRoundTimer",
				true, DVAR_ARCHIVE,
				"Pauses the round timer when the round ends for more relevant times."
			);
		}

		void register_feature_dvars()
		{
			t5m::pluto()->logging()->info("Registering feature dvars.");

			cg_reverseLabels = game::RegisterDvarBool(
				"cg_reverseLabels",
				false, DVAR_ARCHIVE,
				"Reverse the labels of T5-Mod trackers."
			);
			
			cg_drawBlackScreen = game::RegisterDvarBool(
				"cg_drawBlackScreen",
				false, DVAR_ARCHIVE,
				"Draw remaining time til the 25d black screen."
			);

			cg_drawReset = game::RegisterDvarBool(
				"cg_drawReset",
				true, DVAR_ARCHIVE,
				"Draw the current reset time estimate."
			);

			cg_drawBoxError = game::RegisterDvarBool(
				"cg_drawBoxError",
				true, DVAR_ARCHIVE,
				"Draw the box error tracker. (Credit: lveez)"
			);
			
			cg_drawClaymores = game::RegisterDvarBool(
				"cg_drawClaymores",
				false, DVAR_ARCHIVE,
				"Draw the current amount of claymores."
			);
			
			cg_drawGSpawn = game::RegisterDvarBool(
				"cg_drawGSpawn",
				false, DVAR_ARCHIVE,
				"Draw the entity count for the G_Spawn error."
			);

			cg_drawDropsGrabbed = game::RegisterDvarBool(
				"cg_drawDropsGrabbed",
				false, DVAR_ARCHIVE,
				"Draw amount of drops picked up on the current round."
			);

			cg_drawVelocity = game::RegisterDvarBool(
				"cg_drawVelocity",
				false, DVAR_ARCHIVE,
				"Draw the current and max velocity values."
			);

			cg_fixedBackspeed = game::RegisterDvarBool(
				"cg_fixedBackspeed",
				true, DVAR_ARCHIVE,
				"Fix backspeed to match console."
			);

			cg_alwaysFirstCharacter = game::RegisterDvarBool(
				"cg_alwaysFirstCharacter",
				false, DVAR_ARCHIVE,
				"Set your character to the first one on every map. (Vanilla feature)"
			);

			cg_enableMuleKick = game::RegisterDvarBool(
				"cg_enableMuleKick",
				true, DVAR_ARCHIVE,
				"Toggle if mule kick should spawn on the next map restart."
			);

			cg_muteCharacters = game::RegisterDvarBool(
				"cg_muteCharacters",
				false, DVAR_ARCHIVE,
				"Mute character voicelines."
			);

			cg_muteZombies = game::RegisterDvarBool(
				"cg_muteZombies",
				false, DVAR_ARCHIVE,
				"Mute zombie screams."
			);

			cg_muteExcavatorAlarms = game::RegisterDvarBool(
				"cg_muteExcavatorAlarms",
				false, DVAR_ARCHIVE,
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
				game::RegisterDvarBool("scr_zm_extra_perk_all", value, DVAR_ARCHIVE, "");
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
			//auto* drawIdentifier = game::GetDvar("cg_drawIdentifier");

			// patch prevention
			if (flashScriptHashes && flashScriptHashes->current.integer != 1)
			{
				flashScriptHashes->current.integer = 1;
			}

			// splice prevention
			/*if (drawIdentifier && drawIdentifier->current.integer != 1)
			{
				drawIdentifier->current.integer = 1;
			}*/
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
				config::init_config();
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