#include <std_include.hpp>

#include "dvars.hpp"

namespace components::game_ui
{
	static game::structs::dvar_s* pl_pauseMenuBlur;
	static game::structs::dvar_s* pl_alwaysShowAmmo;

	static game::structs::dvar_s* pl_fov;
	static game::structs::dvar_s* pl_fovScale;
	static game::structs::dvar_s* pl_viewModelFov;

	static game::structs::dvar_s* pl_scoreBgColor;
	static game::structs::dvar_s* pl_scorePlayer0_Color;
	static game::structs::dvar_s* pl_scorePlayer1_Color;
	static game::structs::dvar_s* pl_scorePlayer2_Color;
	static game::structs::dvar_s* pl_scorePlayer3_Color;

	static game::structs::dvar_s* pl_reloadWarningColor1;
	static game::structs::dvar_s* pl_reloadWarningColor2;

	static game::structs::dvar_s* pl_lowAmmoWarningColor1;
	static game::structs::dvar_s* pl_lowAmmoWarningColor2;

	static game::structs::dvar_s* pl_noAmmoWarningColor1;
	static game::structs::dvar_s* pl_noAmmoWarningColor2;

	namespace
	{
		void register_syncs()
		{
			dvars::register_sync<bool>("cg_drawpaused", []
			{
				const bool is_frontend = game::get_game_type() == game::GAMETYPE_FRONTEND;
				const bool blur = pl_pauseMenuBlur && pl_pauseMenuBlur->current.enabled;
				return blur ? true : (is_frontend ? false : !game::is_paused());
			});

			// ammo counter fades
			{
				dvars::register_sync<float>("hud_fade_ammodisplay", []
				{
					return pl_alwaysShowAmmo && pl_alwaysShowAmmo->current.enabled ? 0.0f : 8.0f;
				});

				dvars::register_sync<float>("hud_fade_offhand", []
				{
					return pl_alwaysShowAmmo && pl_alwaysShowAmmo->current.enabled ? 0.0f : 8.0f;
				});
			}

			// scoreboard
			{
				dvars::register_sync<game::color_t>("cg_ScoresColor_Zombie", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_scoreBgColor, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});

				dvars::register_sync<game::color_t>("cg_ScoresColor_Gamertag_0", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_scorePlayer0_Color, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});

				dvars::register_sync<game::color_t>("cg_ScoresColor_Gamertag_1", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_scorePlayer1_Color, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});

				dvars::register_sync<game::color_t>("cg_ScoresColor_Gamertag_2", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_scorePlayer2_Color, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});

				dvars::register_sync<game::color_t>("cg_ScoresColor_Gamertag_3", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_scorePlayer3_Color, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});
			}

			// reload warning
			{
				dvars::register_sync<game::color_t>("lowAmmoWarningColor1", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_reloadWarningColor1, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});

				dvars::register_sync<game::color_t>("lowAmmoWarningColor2", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_reloadWarningColor2, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});
			}

			// low ammo warning
			{
				dvars::register_sync<game::color_t>("lowAmmoWarningNoReloadColor1", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_lowAmmoWarningColor1, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});

				dvars::register_sync<game::color_t>("lowAmmoWarningNoReloadColor2", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_lowAmmoWarningColor2, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});
			}

			// no ammo warning
			{
				dvars::register_sync<game::color_t>("lowAmmoWarningNoAmmoColor1", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_noAmmoWarningColor1, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});

				dvars::register_sync<game::color_t>("lowAmmoWarningNoAmmoColor2", []
				{
					float color[4]{};
					game::funcs::Dvar_GetUnpackedColor(pl_noAmmoWarningColor2, color);

					return game::color_t
					{
						color[0],
						color[1],
						color[2],
						color[3]
					};
				});
			}
		}

		void apply_fov()
		{
			const auto fov = std::to_string(pl_fov->current.value);
			const auto fov_scale = std::to_string(pl_fovScale->current.value);
			const auto view_model_fov = std::to_string(pl_viewModelFov->current.value);

			game::funcs::Dvar_SetFromStringByNameFromSource("cg_fov",			fov.c_str(),				game::structs::DVAR_SOURCE_CT5, 0);
			game::funcs::Dvar_SetFromStringByNameFromSource("cg_fovScale",	fov_scale.c_str(),			game::structs::DVAR_SOURCE_CT5, 0);
			game::funcs::Dvar_SetFromStringByNameFromSource("cg_fov_default",	view_model_fov.c_str(),		game::structs::DVAR_SOURCE_CT5, 0);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			pl_pauseMenuBlur = game::funcs::Dvar_RegisterBool("pl_pauseMenuBlur", true, game::structs::DVAR_ARCHIVE, "");
			pl_alwaysShowAmmo = game::funcs::Dvar_RegisterBool("pl_alwaysShowAmmo", false, game::structs::DVAR_ARCHIVE, "");

			pl_fov = game::funcs::Dvar_RegisterFloat("pl_fov", 65.0f, 65.0f, 120.0f, game::structs::DVAR_ARCHIVE, "");
			pl_fovScale = game::funcs::Dvar_RegisterFloat("pl_fovScale", 1.0f, 0.2f, 2.0f, game::structs::DVAR_ARCHIVE, "");
			pl_viewModelFov = game::funcs::Dvar_RegisterFloat("pl_viewModelFov", 65.0f, 65.0f, 120.0f, game::structs::DVAR_ARCHIVE, "");

			pl_scoreBgColor = game::funcs::Dvar_RegisterColor("pl_scoreBgColor", 0.209f, 0.0f, 0.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			pl_scorePlayer0_Color = game::funcs::Dvar_RegisterColor("pl_scorePlayer0_Color", 1.0f, 1.0f, 1.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			pl_scorePlayer1_Color = game::funcs::Dvar_RegisterColor("pl_scorePlayer1_Color", 0.486f, 0.812f, 0.933f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			pl_scorePlayer2_Color = game::funcs::Dvar_RegisterColor("pl_scorePlayer2_Color", 0.965f, 0.792f, 0.314f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			pl_scorePlayer3_Color = game::funcs::Dvar_RegisterColor("pl_scorePlayer3_Color", 0.514f, 0.925f, 0.533f, 1.0f, game::structs::DVAR_ARCHIVE, "");

			pl_reloadWarningColor1 = game::funcs::Dvar_RegisterColor("pl_reloadWarningColor1", 0.901f, 0.901f, 0.901f, 0.8f, game::structs::DVAR_ARCHIVE, "");
			pl_reloadWarningColor2 = game::funcs::Dvar_RegisterColor("pl_reloadWarningColor2", 1.0f, 1.0f, 1.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");

			pl_lowAmmoWarningColor1 = game::funcs::Dvar_RegisterColor("pl_lowAmmoWarningColor1", 0.701f, 0.701f, 0.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			pl_lowAmmoWarningColor2 = game::funcs::Dvar_RegisterColor("pl_lowAmmoWarningColor2", 1.0f, 1.0f, 0.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");

			pl_noAmmoWarningColor1 = game::funcs::Dvar_RegisterColor("pl_noAmmoWarningColor1", 0.8f, 0.0f, 0.0f, 0.8f, game::structs::DVAR_ARCHIVE, "");
			pl_noAmmoWarningColor2 = game::funcs::Dvar_RegisterColor("pl_noAmmoWarningColor2", 1.0f, 0.0f, 0.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");

			register_syncs();
		}

		void on_game_init() override
		{
			const auto fov = game::get_dvar_float("cg_fov");
			const auto fov_scale = game::get_dvar_float("cg_fovScale");
			const auto fov_default = game::get_dvar_float("cg_fov_default");

			game::funcs::Dvar_SetFloatByName("pl_fov",				fov);
			game::funcs::Dvar_SetFloatByName("pl_fovScale",		fov_scale);
			game::funcs::Dvar_SetFloatByName("pl_viewModelFov",	fov_default);
		}

		void register_settings() override
		{
			static auto* game_ui = new settings::Category("tab.game_ui");
			settings::register_category(game_ui);

			// pause blur toggle
			{
				static auto* pause_blur = new settings::Toggle(
					"game_ui.pause_menu_blur",
					"game_ui.pause_menu_blur.description",
					"pl_pauseMenuBlur"
				);
				settings::register_setting(pause_blur, game_ui);
			}

			// constantly showing ammo
			{
				static auto* always_show_ammo = new settings::Toggle(
					"game_ui.always_show_ammo",
					"game_ui.always_show_ammo.description",
					"pl_alwaysShowAmmo"
				);
				settings::register_setting(always_show_ammo, game_ui);
			}

			// hud
			{
				static auto* draw_hud = new settings::Toggle(
					"game_ui.show_hud",
					"game_ui.show_hud.description",
					"cg_drawHUD"
				);
				settings::register_setting(draw_hud, game_ui);
			}

			// safe area
			{
				static auto* safe_area_sep = new settings::Separator("game_ui.safe_area_options");
				settings::register_setting(safe_area_sep, game_ui);

				// horizontal
				{
					static auto* horizontal_offset = new settings::PreciseSlider(
						"game_ui.horizontal_offset",
						"game_ui.horizontal_offset.description",
						"safearea_adjusted_horizontal",
						0.05f,
						0.10f
					);
					settings::register_setting(horizontal_offset, game_ui);
				}

				// vertical
				{
					static auto* vertical_offset = new settings::PreciseSlider(
						"game_ui.vertical_offset",
						"game_ui.vertical_offset.description",
						"safearea_adjusted_vertical",
						0.05f,
						0.10f
					);
					settings::register_setting(vertical_offset, game_ui);
				}

				// apply
				{
					static auto* apply = new settings::Button("game_ui.apply_safe_area", "", []
					{
						game::command::execute("vid_restart");
					});
					settings::register_setting(apply, game_ui);
				}
			}

			// fov
			{
				static auto* fov_sep = new settings::Separator("game_ui.fov_options");
				settings::register_setting(fov_sep, game_ui);

				// fov
				{
					static auto* base_fov = new settings::PreciseSlider(
						"game_ui.fov",
						"game_ui.fov.description",
						"pl_fov",
						1.0f,
						2.0f
					);
					settings::register_setting(base_fov, game_ui);
				}

				// fov scale
				{
					static auto* base_fov_scale = new settings::PreciseSlider(
						"game_ui.fov_scale",
						"game_ui.fov_scale.description",
						"pl_fovScale",
						0.1f,
						0.2f
					);
					settings::register_setting(base_fov_scale, game_ui);
				}

				// view model fov
				{
					static auto* view_model_fov = new settings::PreciseSlider(
						"game_ui.view_model_fov",
						"game_ui.view_model_fov.description",
						"pl_viewModelFov",
						1.0f,
						2.0f
					);
					settings::register_setting(view_model_fov, game_ui);
				}

				// apply
				{
					static auto* apply = new settings::Button(
						"game_ui.apply_fov",
						"",
						apply_fov
					);
					settings::register_setting(apply, game_ui);
				}
			}

			// score colors
			{
				static auto* score_colors_sep = new settings::Separator("game_ui.scoreboard_colors");
				settings::register_setting(score_colors_sep, game_ui);

				// background color
				{
					static auto* bg_color = new settings::Color(
						"game_ui.scoreboard_background_color",
						"",
						"pl_scoreBgColor"
					);
					settings::register_setting(bg_color, game_ui);
				}

				// player 1 color
				{
					static auto* player0_color = new settings::Color(
						"game_ui.player_1_color",
						"",
						"pl_scorePlayer0_Color"
					);
					settings::register_setting(player0_color, game_ui);
				}

				// player 2 color
				{
					static auto* player1_color = new settings::Color(
						"game_ui.player_2_color",
						"",
						"pl_scorePlayer1_Color"
					);
					settings::register_setting(player1_color, game_ui);
				}

				// player 3 color
				{
					static auto* player2_color = new settings::Color(
						"game_ui.player_3_color",
						"",
						"pl_scorePlayer2_Color"
					);
					settings::register_setting(player2_color, game_ui);
				}

				// player 4 color
				{
					static auto* player3_color = new settings::Color(
						"game_ui.player_4_color",
						"",
						"pl_scorePlayer3_Color"
					);
					settings::register_setting(player3_color, game_ui);
				}
			}

			// reload warning colors
			{
				static auto* reload_colors_sep = new settings::Separator("game_ui.reload_warning");
				settings::register_setting(reload_colors_sep, game_ui);

				{
					static auto* reload_color1 = new settings::Color(
						"game_ui.reload_warning_color_1",
						"",
						"pl_reloadWarningColor1"
					);
					settings::register_setting(reload_color1, game_ui);
				}

				{
					static auto* reload_color2 = new settings::Color(
						"game_ui.reload_warning_color_2",
						"",
						"pl_reloadWarningColor2"
					);
					settings::register_setting(reload_color2, game_ui);
				}
			}

			// low ammo warning colors
			{
				static auto* low_ammo_colors_sep = new settings::Separator("game_ui.low_ammo_warning");
				settings::register_setting(low_ammo_colors_sep, game_ui);

				{
					static auto* low_ammo_color1 = new settings::Color(
						"game_ui.low_ammo_warning_color_1",
						"",
						"pl_lowAmmoWarningColor1"
					);
					settings::register_setting(low_ammo_color1, game_ui);
				}

				{
					static auto* low_ammo_color2 = new settings::Color(
						"game_ui.low_ammo_warning_color_2",
						"",
						"pl_lowAmmoWarningColor2"
					);
					settings::register_setting(low_ammo_color2, game_ui);
				}
			}

			// no ammo warning colors
			{
				static auto* no_ammo_colors_sep = new settings::Separator("game_ui.no_ammo_warning");
				settings::register_setting(no_ammo_colors_sep, game_ui);

				{
					static auto* no_ammo_color1 = new settings::Color(
						"game_ui.no_ammo_warning_color_1",
						"",
						"pl_noAmmoWarningColor1"
					);
					settings::register_setting(no_ammo_color1, game_ui);
				}

				{
					static auto* no_ammo_color2 = new settings::Color(
						"game_ui.no_ammo_warning_color_2",
						"",
						"pl_noAmmoWarningColor2"
					);
					settings::register_setting(no_ammo_color2, game_ui);
				}
			}
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::game_ui;
		}
	};
}

REGISTER_COMPONENT(components::game_ui::component)
