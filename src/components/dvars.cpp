#include <std_include.hpp>

#include "dvars.hpp"

namespace dvars
{
	game::dvar_s* pl_drawWatermark;

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			pl_drawWatermark = game::Dvar_RegisterBool("pl_drawWatermark", true, game::DVAR_ARCHIVE, "");
		}

		component_priority priority() const override
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(dvars::component)
