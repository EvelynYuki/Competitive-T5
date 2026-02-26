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
			const auto invalid_source = source != game::DVAR_SOURCE_EXTERNAL && source != game::DVAR_SOURCE_CT5;

			// prevent ziplines and other stuff setting the fov
			if (is_fov && invalid_source)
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
			dvar_set_variant_hook.create(game::Dvar_SetVariant, dvar_set_variant_stub);
			dvar_sync::init();
		}

		component_priority priority() const override
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(dvars::component)
