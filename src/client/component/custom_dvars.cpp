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
			// cg_drawIdentifier
			game::Dvar_RegisterInt("cg_drawIdentifier", 1, 0, 1, DVAR_ARCHIVE, "Draw identifier for splice prevention.");

			// cg_drawBoxError
			game::Dvar_RegisterInt("cg_drawBoxError", 0, 0, 1, DVAR_ARCHIVE, "Draw live box error tracker.");

			// cg_drawReset
			game::Dvar_RegisterInt("cg_drawReset", 0, 0, 1, DVAR_ARCHIVE, "Draw current game reset info.");

			// cg_drawGSpawn
			game::Dvar_RegisterInt("cg_drawGSpawn", 0, 0, 1, DVAR_ARCHIVE, "Draw the current amount of entities towards the G_Spawn error. ");

			// cg_drawFrameTime
			game::Dvar_RegisterInt("cg_drawFrameTime", 0, 0, 1, DVAR_ARCHIVE, "Draw current frame time for the 25 day black screen.");
		}
	};
}

REGISTER_COMPONENT(custom_dvars::component)