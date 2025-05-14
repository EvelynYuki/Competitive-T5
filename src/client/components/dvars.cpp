#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include <utils/memory.hpp>

namespace dvars
{
	namespace
	{
		void init_t5m_dvars()
		{
			game::Dvar_RegisterInt("cg_reverseLabels", 0, 0, 1, DVAR_ARCHIVE, 
				"Reverse labels of T5M debug text.");
			
			game::Dvar_RegisterInt("cg_drawIdentifier", 1, 0, 1, DVAR_ARCHIVE, 
				"Draw identifier for splice prevention.");
			
			game::Dvar_RegisterInt("cg_drawBoxError", 0, 0, 1, DVAR_ARCHIVE, 
				"Draw live box error tracker.");
			
			game::Dvar_RegisterInt("cg_drawReset", 0, 0, 1, DVAR_ARCHIVE, 
				"Draw current game reset info.");
			
			game::Dvar_RegisterInt("cg_drawGSpawn", 0, 0, 1, DVAR_ARCHIVE, 
				"Draw the current amount of entities towards the G_Spawn error.");
			
			game::Dvar_RegisterInt("cg_drawFrameTime", 0, 0, 1, DVAR_ARCHIVE, 
				"Draw current frame time for the 25 day black screen.");

			game::Dvar_RegisterInt("cg_drawGameTimer", 1, 0, 1, DVAR_ARCHIVE, 
				"Draw an automatic game timer.");

			game::Dvar_RegisterInt("cg_drawRoundTimer", 0, 0, 1, DVAR_ARCHIVE, 
				"Draw an automatic round timer. This gets disabled on Moon.");
		}

		/*void protect_dvars()
		{
			game::Dvar_RegisterString("zombie_taunt_freq", "", DVAR_CHEAT, "");
		}

		void patch_devmap_cheats()
		{
			// make sure its set to 0
			game::dvar_s* sv_cheats = game::Dvar_FindVar("sv_cheats");
			game::Dvar_SetBool(sv_cheats, false);
		}*/
	}

	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			init_t5m_dvars();
			// protect_dvars();

			// remove cheat protection on cg_fov
			// utils::memory::patch_bytes(0x4A3921, "\x01", 1);

			// prevents sv_cheats from being set to 1 via devmap commands
			// for some reason makes sv_cheats read only so just leave this alone for now
			// utils::memory::patch_call(0x87C798, reinterpret_cast<unsigned int>(patch_devmap_cheats));
		}
	};
}

REGISTER_COMPONENT(dvars::component)