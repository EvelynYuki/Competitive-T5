#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>
#include <components/config/config.hpp>
#include <plugin.hpp>

#include <utils/memory.hpp>
#include <utils/string.hpp>

#include "dvars.hpp"

namespace dvars
{
	timer_dvars game_timer;
	timer_dvars round_timer;
	game::dvar_s* pauseRoundTimer;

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

			pauseRoundTimer = game::RegisterDvarBool(
				"cg_pauseRoundTimer",
				true, DVAR_ARCHIVE,
				"Pauses the round timer when the round ends for more relevant times."
			);
		}

		void register_feature_dvars()
		{
			t5m::pluto()->logging()->info("Registering feature dvars.");

			game::RegisterDvarInt("cg_reverseLabels", 0, 0, 1, DVAR_ARCHIVE, "Reverse the labels of T5-Mod trackers.");
			game::RegisterDvarInt("cg_drawBoxError", 1, 0, 1, DVAR_ARCHIVE, "Draw the box error tracker.");
			game::RegisterDvarInt("cg_drawClaymores", 0, 0, 1, DVAR_ARCHIVE, "Draw the current amount of claymores.");
			game::RegisterDvarInt("cg_drawBlackScreen", 0, 0, 1, DVAR_ARCHIVE, "Draw time remaining til the 25d black screen.");
			game::RegisterDvarInt(
				"cg_drawDropsGrabbed", 0, 0, 1, DVAR_ARCHIVE,
				"Draw amount of drops picked up in the current round."
			);
			game::RegisterDvarInt("cg_drawVelocity", 0, 0, 1, DVAR_ARCHIVE, "Draw the current and max velocity values.");
			game::RegisterDvarInt("cg_fixedBackspeed", 1, 0, 1, DVAR_ARCHIVE, "Fix backspeed to match console.");
			game::RegisterDvarInt(
				"cg_alwaysFirstCharacter", 0, 0, 1, DVAR_ARCHIVE,
				"Toggles setting your character to the first one on every map."
			);
			game::RegisterDvarInt("cg_enableMuleKick", 1, 0, 1, DVAR_ARCHIVE, "Toggle mule kick.");
			game::RegisterDvarInt("cg_muteCharacters", 0, 0, 1, DVAR_ARCHIVE, "Mute character voicelines.");
			game::RegisterDvarInt("cg_muteZombies", 0, 0, 1, DVAR_ARCHIVE, "Mute zombie screams.");
			game::RegisterDvarInt("cg_muteExcavatorAlarms", 0, 0, 1, DVAR_ARCHIVE, "Mute the excavator alarms on Moon.");
		}

		void set_fixed_backspeed()
		{
			game::dvar_s* backSpeedScale = player_backSpeedScale;
			game::dvar_s* strafeSpeedScale = player_strafeSpeedScale;
			const auto fixed_backspeed = game::GetDvarInt("cg_fixedBackspeed");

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

		void set_plutonium_dvars()
		{
			game::dvar_s* flashScriptHashes = game::GetDvar("cg_flashScriptHashes");
			game::dvar_s* drawIdentifier = game::GetDvar("cg_drawIdentifier");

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
			/*set_fixed_backspeed();
			set_norandom_char();
			set_mule_kick();*/
			set_plutonium_dvars();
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
				config::init_config(); // init config after this then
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