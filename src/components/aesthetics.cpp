#include <std_include.hpp>

#include "dvars.hpp"

namespace aesthetics
{
	namespace
	{
		void sync_aesthetic_dvars()
		{
			dvar_sync::register_sync<bool>(
				game::cg_drawpaused, []
				{
					const bool is_frontend = game::get_dvar_string("mapname") == "frontend";
					const bool blur = dvars::pl_enablePauseBlur->current.enabled;
					return blur ? true : (is_frontend ? false : !game::is_paused());
				}
			);

			dvar_sync::register_sync<bool>(
				game::Dvar_FindVar("zombiefive_norandomchar"), []
				{
					return dvars::pl_alwaysFirstCharacter->current.enabled;
				}
			);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			sync_aesthetic_dvars();
		}
	};
}

REGISTER_COMPONENT(aesthetics::component)
