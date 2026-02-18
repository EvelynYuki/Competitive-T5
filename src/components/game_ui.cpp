#include <std_include.hpp>

#include "game_ui.hpp"
#include "dvar_sync.hpp"

namespace game_ui
{
	static game::dvar_s* pl_pauseMenuBlur;
	static game::dvar_s* pl_debugInfoX;
	static game::dvar_s* pl_debugInfoY;

	static game::dvar_s* pl_fov;
	static game::dvar_s* pl_fovScale;
	static game::dvar_s* pl_viewModelFov;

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

			// resolve fov conflicts
			{
				dvar_sync::register_sync<float>(
					game::cg_fov, []
					{
						return pl_fov ? pl_fov->current.value : 65.0f;
					}
				);

				dvar_sync::register_sync<float>(
					game::cg_fovScale, []
					{
						return pl_fovScale ? pl_fovScale->current.value : 1.0f;
					}
				);

				dvar_sync::register_sync<float>(
					game::cg_fov_default, []
					{
						return pl_viewModelFov ? pl_viewModelFov->current.value : 65.0f;
					}
				);
			}

			// cg_debugInfoCornerOffset
			dvar_sync::register_sync<game::vec2_t>(
				game::cg_debugInfoCornerOffset, []
				{
					const auto x = game::get_dvar_float("pl_debugInfoX");
					const auto y = game::get_dvar_float("pl_debugInfoY");
					return game::vec2_t{ x, y };
				}
			);
		}
	}

	void register_settings()
	{
		static auto* game_ui = new settings::Category("Game UI");
		settings::register_category(game_ui);

		// pause blur toggle
		{
			pl_pauseMenuBlur = game::Dvar_RegisterBool("pl_pauseMenuBlur", true, game::DVAR_ARCHIVE, "");
			static auto* pause_blur = new settings::Toggle(
				"Pause Menu Blur",
				"When you pause the game, there will be a blur in the background."
				"\n\nThis option allows you to turn that off to save performance.",
				pl_pauseMenuBlur
			);
			settings::register_setting(pause_blur, game_ui);
		}

		{
			static auto* fov_sep = new settings::Separator("FOV Options");
			settings::register_setting(fov_sep, game_ui);

			// fov
			{
				pl_fov = game::Dvar_RegisterFloat("pl_fov", 65.0f, 65.0f, 120.0f, game::DVAR_ARCHIVE, "");

				static auto* base_fov = new settings::PreciseSlider(
					"Base FOV",
					"Changes the base field of view.",
					pl_fov,
					1.0f,
					2.0f
				);

				settings::register_setting(base_fov, game_ui);
			}

			// fov scale
			{
				pl_fovScale = game::Dvar_RegisterFloat("pl_fovScale", 1.0f, 0.2f, 2.0f, game::DVAR_ARCHIVE, "");

				static auto* base_fov_scale = new settings::PreciseSlider(
					"Base FOV Scale",
					"Changes the base field of view scale.",
					pl_fovScale,
					0.1f,
					0.2f
				);

				settings::register_setting(base_fov_scale, game_ui);
			}

			// view model fov
			{
				pl_viewModelFov = game::Dvar_RegisterFloat("pl_viewModelFov", 65.0f, 65.0f, 120.0f, game::DVAR_ARCHIVE, "");

				static auto* view_model_fov = new settings::PreciseSlider(
					"View Model FOV",
					"Changes the field of view that affects the view model.",
					pl_viewModelFov,
					1.0f,
					2.0f
				);
				settings::register_setting(view_model_fov, game_ui);
			}
		}

		{
			static auto* debug_info_sep = new settings::Separator("Debug Info Options");
			settings::register_setting(debug_info_sep, game_ui);

			// debug info labels
			{
				static auto* info_labels = new settings::Toggle(
					"Debug Info Labels",
					"Allows for toggling of labels from cg_drawFPS, cg_drawReset, etc.",
					game::cg_drawFPSLabels
				);
				settings::register_setting(info_labels, game_ui);
			}

			// debug info position
			{
				pl_debugInfoX = game::Dvar_RegisterFloat("pl_debugInfoX", 0.0f, -200.0f, 640.0f, game::DVAR_ARCHIVE, "");
				pl_debugInfoY = game::Dvar_RegisterFloat("pl_debugInfoY", 16.0f, 16.0f, 640.0f, game::DVAR_ARCHIVE, "");

				static auto* debug_info_x = new settings::PreciseSlider(
					"Debug Info X Position", "",
					pl_debugInfoX
				);
				settings::register_setting(debug_info_x, game_ui);

				static auto* debug_info_y = new settings::PreciseSlider(
					"Debug Info Y Position", "",
					pl_debugInfoY
				);
				settings::register_setting(debug_info_y, game_ui);
			}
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
