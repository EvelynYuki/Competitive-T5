#include <std_include.hpp>

#include "dvars.hpp"

#include <utils/string.hpp>
#include <utils/hook.hpp>

namespace dvars
{
	utils::hook::detour dvar_set_variant_hook;

	// sounds
	game::dvar_s* pl_muteCharacters;
	game::dvar_s* pl_muteZombies;
	game::dvar_s* pl_muteExcavatorAlarms;

	namespace
	{
		void dvar_set_variant_stub(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source)
		{
			const auto* name = dvar->name;
			const auto is_fov = std::strcmp(name, "cg_fov") == 0;
			const auto is_fov_scale = std::strcmp(name, "cg_fovScale") == 0;

			// ziplines and other stuff set the fov
			if ((is_fov || is_fov_scale) && source == game::DVAR_SOURCE_SCRIPT)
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
			pl_muteCharacters = game::Dvar_RegisterBool("pl_muteCharacters", false, game::DVAR_ARCHIVE, "");
			pl_muteZombies = game::Dvar_RegisterBool("pl_muteZombies", false, game::DVAR_ARCHIVE, "");
			pl_muteExcavatorAlarms = game::Dvar_RegisterBool("pl_muteExcavatorAlarms", false, game::DVAR_ARCHIVE, "");

			// fix fov from resetting on map restarts
			dvar_set_variant_hook.create(game::Dvar_SetVariant, dvar_set_variant_stub);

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
