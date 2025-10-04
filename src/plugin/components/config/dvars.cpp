#include <std_include.hpp>

#include "dvars.hpp"
#include "config.hpp"

#include <plugin.hpp>
#include <loader/component_loader.hpp>

#include <utils/memory.hpp>
#include <utils/string.hpp>
#include <utils/hook.hpp>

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

	static std::unordered_map<game::dvar_s*, game::dvar_s*> dvar_update_queue{};

	utils::hook::detour dvar_set_variant_hook;

	namespace
	{
		template <typename register_func, typename... func_args>
		game::dvar_s* register_dvar(game::dvarType_t type, register_func registrar, const char* name, func_args&&... args)
		{
			auto* dvar = registrar(name, std::forward<func_args>(args)...);
			if (dvar)
			{
				dvar->type = type;

				// have to put it in the vector for the config files
				config_dvars.push_back(dvar);
			}
			else
			{
				std::string error = std::format("register_dvar: failed to register \"{}\"", name);
				plugin::pluto()->logging()->error(error);
			}
			return dvar;
		}

		// we seem to register a lot so this just makes it easier
		template <typename T>
		void bulk_register_dvars(const std::vector<dvar_def<T>>& defs)
		{
			for (auto& def : defs)
			{
				// dvar_bool
				if constexpr (std::is_same_v<T, bool>)
				{
					*def.out = register_dvar(
						game::dvarType_t::DVAR_TYPE_BOOL,
						game::RegisterDvarBool,
						def.name,
						def.value,
						static_cast<unsigned __int16>(DVAR_NOFLAG), // shut the compiler up
						def.description
					);
				}
				// dvar_int
				else if constexpr (std::is_same_v<T, int>)
				{
					// realized value_or exists, im so thankful for that
					int min_val = def.min.value_or(INT_MIN);
					int max_val = def.max.value_or(INT_MAX);

					*def.out = register_dvar(
						game::dvarType_t::DVAR_TYPE_INT,
						game::RegisterDvarInt,
						def.name,
						def.value,
						min_val, max_val,
						static_cast<unsigned __int16>(DVAR_NOFLAG), // shut the compiler up
						def.description
					);
				}
				// dvar_float
				else if constexpr (std::is_same_v<T, float>)
				{
					// realized value_or exists, im so thankful for that
					float min_val = def.min.value_or(-FLT_MAX);
					float max_val = def.max.value_or(FLT_MAX);

					*def.out = register_dvar(
						game::dvarType_t::DVAR_TYPE_FLOAT,
						game::RegisterDvarFloat,
						def.name,
						def.value,
						min_val, max_val,
						static_cast<unsigned __int16>(DVAR_NOFLAG), // shut the compiler up
						def.description
					);
				}
				else
				{
					// dumbass you know we don't support this type
					throw new std::exception("bulk_register_dvars: unsupported type");
				}
			}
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
			dvar->type = game::dvarType_t::DVAR_TYPE_FLOAT;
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
			dvar->type = game::dvarType_t::DVAR_TYPE_INT;
			config_dvars.push_back(dvar);
			return dvar;
		}

		void register_general_dvars()
		{
			plugin::pluto()->logging()->info("Registering general dvars.");

			bulk_register_dvars<bool>({
				{ &cg_fixedBackspeed,			"cg_fixedBackspeed",			true,	{}, {},		"Fix backspeed to match console." },
				{ &cg_enableKnifeLunge,			"cg_enableKnifeLunge",			true,	{}, {},		"Enable lunging when you knife." },
				{ &cg_alwaysFirstCharacter,		"cg_alwaysFirstCharacter",		false,	{}, {},		"Set your character to the first one on every map."	},
				{ &cg_enableMuleKick,			"cg_enableMuleKick",			true,	{}, {},		"Toggle if mule kick should spawn on the next map restart."	},
				{ &cg_drawMenuBlur,				"cg_drawMenuBlur",				true,	{}, {},		"Toggle drawing of the blur in menus, such as the pause menu." },
				{ &cg_muteCharacters,			"cg_muteCharacters",			false,	{}, {},		"Mute character voicelines." },
				{ &cg_muteZombies,				"cg_muteZombies",				false,	{}, {},		"Mute zombie screams." },
				{ &cg_muteExcavatorAlarms,		"cg_muteExcavatorAlarms",		false,	{}, {},		"Mute the excavator alarms on Moon." },
			});
		}

		void register_timer_dvars()
		{
			plugin::pluto()->logging()->info("Registering timer dvars.");

			bulk_register_dvars<bool>({
				{ &cg_drawGameTimer,	"cg_drawGameTimer",		true,	{}, {},		"Draw an automatic game timer. (Solo Only)" },
				{ &cg_drawGameTimerMS,	"cg_drawGameTimerMS",	true,	{}, {},		"Draw the game timer milliseconds." },
				{ &cg_gameTimerShadow,	"cg_gameTimerShadow",	true,	{}, {},		"Draw a text shadow behind the game timer." },
			});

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

			plugin::pluto()->logging()->info("Registering round timer dvars.");

			bulk_register_dvars<bool>({
				{ &cg_drawRoundTimer,	"cg_drawRoundTimer",	true,	{}, {},	  "Draw an automatic round timer. Disabled on Moon." },
				{ &cg_drawRoundTimerMS,	"cg_drawRoundTimerMS",	true,	{}, {},	  "Draw the round timer milliseconds." },
				{ &cg_pauseRoundTimer,	"cg_pauseRoundTimer",	true,	{}, {},	  "Pause the round timer when the round ends for more relevant times." },
				{ &cg_roundTimerShadow,	"cg_roundTimerShadow",	true,	{}, {},	  "Draw a text shadow behind the round timer." },
			});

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

		void register_ingame_tracker_dvars()
		{
			plugin::pluto()->logging()->info("Registering in-game tracker dvars.");

			bulk_register_dvars<bool>({
				{ &cg_reverseLabels,	"cg_reverseLabels",		false,		{}, {},		"Reverse the labels of in-game trackers." },
				{ &cg_drawBlackScreen,	"cg_drawBlackScreen",	false,		{}, {},		"Draw remaining time til the 25d black screen." },
				{ &cg_drawReset,		"cg_drawReset",			false,		{}, {},		"Draw the current reset time estimate." },
				{ &cg_drawBoxError,		"cg_drawBoxError",		false,		{}, {},		"Draw the box error tracker. (Credit: lveez)" },
				{ &cg_drawClaymores,	"cg_drawClaymores",		false,		{}, {},		"Draw the current amount of claymores." },
				{ &cg_drawGSpawn,		"cg_drawGSpawn",		false,		{}, {},		"Draw the entity count for the G_Spawn error." },
				{ &cg_drawDropsGrabbed, "cg_drawDropsGrabbed",	false,		{}, {},		"Draw amount of drops picked up on the current round." },
				{ &cg_drawVelocity,		"cg_drawVelocity",		false,		{}, {},		"Draw the current and max velocity values." },
			});
		}

		template <typename T>
		void sync_dvar(game::dvar_s* dvar, const T& new_value)
		{
			// dvar isnt valid
			if (!dvar)
			{
				return;
			}

			// dvar_bool
			if constexpr (std::is_same_v<T, bool>)
			{
				if (dvar->current.enabled != new_value)
				{
					dvar->current.enabled = new_value;
				}
			}
			// dvar_int
			else if constexpr (std::is_same_v<T, int>)
			{
				if (dvar->current.integer != new_value)
				{
					dvar->current.integer = new_value;
				}
			}
			// dvar_float
			else if constexpr (std::is_same_v<T, float>)
			{
				if (dvar->current.value != new_value)
				{
					dvar->current.value = new_value;
				}
			}
			// dvar_string
			else if constexpr (std::is_same_v<T, const char*>)
			{
				if (!utils::string::compare(dvar->current.string, new_value))
				{
					dvar->current.string = new_value;
				}
			}
		}

		void check_debug_offset()
		{
			float offset_y = game::cg_debugInfoCornerOffset->current.vector[1];
			if (offset_y < 16)
			{
				const float x = game::cg_debugInfoCornerOffset->current.vector[0];
				game::Dvar_SetVec2(game::cg_debugInfoCornerOffset, x, 16.0);
			}
		}

		scheduler::evaluation sync_dvars()
		{
			try
			{
				sync_dvar(game::player_backSpeedScale,		cg_fixedBackspeed->current.enabled ? 1.0f : 0.7f);
				sync_dvar(game::player_strafeSpeedScale,	cg_fixedBackspeed->current.enabled ? 1.0f : 0.8f);
				sync_dvar(game::aim_automelee_enabled,		cg_enableKnifeLunge->current.enabled ? true : false);

				// menu blur
				const auto is_frontend = game::get_map_name() == "frontend";
				sync_dvar(
					game::cg_drawpaused,
					cg_drawMenuBlur->current.enabled
					? true
					// always false on the main menu
					: is_frontend ? false : !game::is_paused()
				);

				// gsc set dvars
				sync_dvar(
					game::Dvar_FindVar("scr_zm_extra_perk_all"),
					cg_enableMuleKick->current.enabled
					? static_cast<const char*>("1") // the type REALLY MATTERS HERE
					: static_cast<const char*>("0")
				);
				sync_dvar(
					game::Dvar_FindVar("zombiefive_norandomchar"),
					cg_alwaysFirstCharacter->current.enabled ? true : false
				);

				// these need to always be on
				sync_dvar(game::Dvar_FindVar("cg_flashScriptHashes"),	1);
				sync_dvar(game::Dvar_FindVar("cg_drawIdentifier"),		1);

				// prevent people from covering the identifier
				// with cg_drawFPS and other draw dvars
				check_debug_offset();
			}
			catch (const std::exception& e)
			{
				std::string msg = "Exception in sync_dvars: " + std::string(e.what());
				plugin::pluto()->logging()->error(msg);
			}

			return scheduler::reschedule;
		}

		void dvar_set_variant_stub(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source)
		{
			const char* dvar_name = dvar->name;
			bool is_fov = utils::string::compare(dvar_name, "cg_fov")
				|| utils::string::compare(dvar_name, "cg_fovScale");

			// prevent fov resetting via gsc
			if (is_fov && source != game::DVAR_SOURCE_EXTERNAL)
			{
				return;
			}

			dvar_set_variant_hook.invoke(dvar, value, source);
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			plugin::pluto()->callbacks()->on_after_dvar_init([]()
			{
				register_general_dvars();
				register_timer_dvars();
				register_ingame_tracker_dvars();
				
				config::init();

				// theres certain dvars that need to be synced
				plugin::pluto()->scheduler()->every(
					sync_dvars,
					50,
					scheduler::thread::main
				);
			});

			// need to prevent fov from ever resetting
			dvar_set_variant_hook.create(0x861DE0, dvar_set_variant_stub);
		}
	};
}

REGISTER_COMPONENT(dvars::component)