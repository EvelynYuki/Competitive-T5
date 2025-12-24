#include <std_include.hpp>

#include "dvars.hpp"

#include <utils/string.hpp>
#include <utils/hook.hpp>

namespace dvars
{
	utils::hook::detour dvar_set_variant_hook;

	// general
	game::dvar_s* pl_drawWatermark;
	game::dvar_s* pl_alwaysFirstCharacter;
	game::dvar_s* pl_enablePauseBlur;

	// gameplay
	game::dvar_s* pl_fixedBackspeed;
	game::dvar_s* pl_enableKnifeLunge;
	game::dvar_s* pl_enableMuleKick;

	// sounds
	game::dvar_s* pl_muteCharacters;
	game::dvar_s* pl_muteZombies;
	game::dvar_s* pl_muteExcavatorAlarms;

	namespace
	{
		void dvar_set_variant_stub(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source)
		{
			const char* dvar_name = dvar->name;
			bool is_fov = utils::string::compare(dvar_name, "cg_fov")
				|| utils::string::compare(dvar_name, "cg_fovScale");

			// it has to be external, thats the console dvar source
			if (is_fov && source != game::DVAR_SOURCE_EXTERNAL)
			{
				return;
			}

			dvar_set_variant_hook.invoke(dvar, value, source);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			pl_drawWatermark = game::Dvar_RegisterBool("pl_drawWatermark", true, game::DVAR_ARCHIVE, "");
			pl_alwaysFirstCharacter = game::Dvar_RegisterBool("pl_alwaysFirstCharacter", false, game::DVAR_ARCHIVE, "");
			pl_enablePauseBlur = game::Dvar_RegisterBool("pl_enablePauseBlur", true, game::DVAR_ARCHIVE, "");

			pl_fixedBackspeed = game::Dvar_RegisterBool("pl_fixedBackspeed", true, game::DVAR_ARCHIVE, "");
			pl_enableKnifeLunge = game::Dvar_RegisterBool("pl_enableKnifeLunge", true, game::DVAR_ARCHIVE, "");
			pl_enableMuleKick = game::Dvar_RegisterBool("pl_enableMuleKick", true, game::DVAR_ARCHIVE, "");

			pl_muteCharacters = game::Dvar_RegisterBool("pl_muteCharacters", false, game::DVAR_ARCHIVE, "");
			pl_muteZombies = game::Dvar_RegisterBool("pl_muteZombies", false, game::DVAR_ARCHIVE, "");
			pl_muteExcavatorAlarms = game::Dvar_RegisterBool("pl_muteExcavatorAlarms", false, game::DVAR_ARCHIVE, "");

			// fix fov from resetting on map restarts
			dvar_set_variant_hook.create(0x861DE0, dvar_set_variant_stub);

			// setup syncing logic
			dvar_sync::init();
		}

		component_priority priority() const override
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(dvars::component)
