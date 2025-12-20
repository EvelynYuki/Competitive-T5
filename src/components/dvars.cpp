#include <std_include.hpp>

#include "dvars.hpp"

namespace dvars
{
	game::dvar_s* cg_drawPluginWatermark;

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			cg_drawPluginWatermark = game::RegisterDvarBool("cg_drawPluginWatermark", true, game::DVAR_ARCHIVE, "");
		}

		component_priority priority() const override
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(dvars::component)
