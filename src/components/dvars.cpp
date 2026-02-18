#include <std_include.hpp>

#include "dvar_sync.hpp"

#include <utils/string.hpp>
#include <utils/hook.hpp>

namespace dvars
{
	utils::hook::detour dvar_set_variant_hook;

	namespace
	{
		void dvar_set_variant_stub(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source)
		{
			const auto is_fov = dvar == game::cg_fov || dvar == game::cg_fovScale;

			// ziplines and other stuff set the fov
			if (is_fov && source == game::DVAR_SOURCE_SCRIPT)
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
