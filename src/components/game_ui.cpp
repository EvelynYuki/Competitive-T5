#include <std_include.hpp>

#include "game_ui.hpp"
#include "dvars.hpp"

namespace game_ui
{
	static game::dvar_s* pl_pauseMenuBlur;

	namespace
	{
		void register_syncs()
		{
			dvar_sync::register_sync<bool>(
				game::cg_drawpaused, []
				{
					const bool is_frontend = game::get_dvar_string("mapname") == "frontend";
					const bool blur = pl_pauseMenuBlur && pl_pauseMenuBlur->current.enabled;
					return blur ? true : (is_frontend ? false : !game::is_paused());
				}
			);
		}
	}

	void register_settings()
	{
		static auto* category = new settings::Category("Game UI");
		settings::register_category(category);

		// pause blur toggle
		{
			pl_pauseMenuBlur = game::Dvar_RegisterBool("pl_pauseMenuBlur", true, game::DVAR_ARCHIVE, "");
			static auto* pause_blur = new settings::Toggle(
				"Pause Menu Blur",
				"When you pause the game, there will be a blur in the background."
				"\n\nThis option allows you to turn that off to save performance.",
				pl_pauseMenuBlur
			);
			settings::register_setting(pause_blur, category);
		}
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
