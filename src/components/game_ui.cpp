#include <std_include.hpp>

#include "game_ui.hpp"
#include "dvars.hpp"

namespace game_ui
{
	namespace
	{
		void register_syncs()
		{
			dvar_sync::register_sync<bool>(
				game::cg_drawpaused, []
				{
					const bool is_frontend = game::get_dvar_string("mapname") == "frontend";
					const bool blur = dvars::pl_enablePauseBlur->current.enabled;
					return blur ? true : (is_frontend ? false : !game::is_paused());
				}
			);
		}
	}

	void register_settings()
	{

	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			register_syncs();
		}
	};
}

REGISTER_COMPONENT(game_ui::component)
