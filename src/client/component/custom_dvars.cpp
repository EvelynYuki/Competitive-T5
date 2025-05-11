#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "component/scheduler.hpp"

//
// custom dvars for t5 mod
//
namespace custom_dvars
{
	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			// cg_drawGameId
			game::Dvar_RegisterInt("cg_drawGameId", 1, 0, 1, DVAR_ARCHIVE, "Draw game identifier to prevent splicing.");

			// cg_drawBoxError
			game::Dvar_RegisterInt("cg_drawBoxError", 0, 0, 1, DVAR_ARCHIVE, "Draw live box error tracker.");

			// cg_drawReset
			game::Dvar_RegisterInt("cg_drawReset", 0, 0, 1, DVAR_ARCHIVE, "Draw reset tracker.");
		}
	};
}

REGISTER_COMPONENT(custom_dvars::component)