#include <std_include.hpp>

#include "callbacks.hpp"
#include "box_restart.hpp"
#include "dvars.hpp"

namespace components::trackers
{
	static game::structs::dvar_s* pl_debugInfoX;
	static game::structs::dvar_s* pl_debugInfoY;

#ifdef ILLEGAL_TRACKERS
	static game::structs::dvar_s* pl_dropsGrabbed;
	static game::structs::dvar_s* pl_drawClaymores;
#endif
	static game::structs::dvar_s* pl_drawHitsRemaining;

	utils::hook::detour cg_draw_fps_hook;
#ifdef ILLEGAL_TRACKERS
	int powerups_grabbed = 0;
#endif

	namespace
	{
	#ifdef ILLEGAL_TRACKERS
		// TODO: get the structs for this, still untested but should work (in theory)
		int get_claymore_count()
		{
			auto* gentities = reinterpret_cast<gentity_s*>(0x1A7981C);
			auto num_entities = *game::vars::num_entities;
			int clay_count = 0;

			for (int i = 0; i < num_entities; ++i)
			{
				auto ent = &gentities[i];

				if (!ent->r.inuse)
				{
					continue;
				}

				const auto* model_name = game::funcs::SL_ConvertToString(ent->model);
				if (!model_name)
				{
					continue;
				}

				// TODO: verify this name
				if (utils::string::compare(model_name, "weapon_claymore_no_legs"))
				{
					clay_count++;
				}
			}

			return clay_count;
		}
	#endif

		int get_hits_remaining()
		{
			const auto variables = game::get_free_variables();
			return static_cast<int>(variables / 9.25);
		}

		void draw_trackers(float& y)
		{
			if (const int count = box_restart::displayed_restarts())
			{
				y += game::drawing::debug_line(std::format("box restarts: {}", count), y);
			}
			const auto show_labels = game::get_dvar_bool("cg_drawFPSLabels");

		#ifdef ILLEGAL_TRACKERS
			if (game::get_dvar_bool("pl_dropsGrabbed"))
			{
				const auto text = show_labels
					? powerups_grabbed == 1
					? std::format("{} drop grabbed", powerups_grabbed)
					: std::format("{} drops grabbed", powerups_grabbed)
					: std::format("{}", powerups_grabbed);
				y += game::drawing::debug_line(text, y);
			}

			if (game::get_dvar_bool("pl_drawClaymores"))
			{
				const auto clays = get_claymore_count();
				const auto text = show_labels
					? clays == 1
					? std::format("{} claymore", clays)
					: std::format("{} claymores", clays)
					: std::format("{}", clays);
				y += game::drawing::debug_line(text, y);
			}
		#endif

			if (game::get_dvar_bool("pl_drawHitsRemaining"))
			{
				const auto hits = get_hits_remaining();
				const auto text = show_labels
					? hits == 1
					? std::format("{} hit left", hits)
					: std::format("{} hits left", hits)
					: std::format("{}", hits);
				y += game::drawing::debug_line(text, y);
			}

			// campaign speedruns require this information
			// doa might also require it soon
			if (game::get_game_type() == game::GAMETYPE_SP
				|| game::get_game_type() == game::GAMETYPE_ZT)
			{
				const auto fov = game::get_dvar_float("cg_fov");
				const auto fov_min = game::get_dvar_float("cg_fovMin");
				const auto fov_scale = game::get_dvar_float("cg_fovScale");

				const auto text = std::format("{:.2f}, {:.2f}, {:.2f}", fov, fov_scale, fov_min);
				y += game::drawing::debug_line(text.c_str(), y);
			}
		}

		float cg_draw_fps_stub(int localClientNum, const game::structs::ScreenPlacement* scrPlace,
			float y, game::structs::meminfo_t* meminfo)
		{
			if (game::get_dvar_int("cg_drawFPS") > 0
				|| game::get_game_type() == game::GAMETYPE_SP)
			{
				y = cg_draw_fps_hook.invoke<float>(localClientNum, scrPlace, y, meminfo);
			}

			// don't draw for non-host players
			if (game::is_non_host())
			{
				return y;
			}

			draw_trackers(y);
			return y;
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			cg_draw_fps_hook.create(game::funcs::CG_DrawFPS, cg_draw_fps_stub);

			// force CG_DrawFps to always run
			utils::hook::nop(0x5BF13C, 2);
			utils::hook::nop(0x5BF148, 2);

		#ifdef ILLEGAL_TRACKERS
			// notify listener for powerup grab
			callbacks::on_gsc_notify("powerup_grabbed", []
			{
				powerups_grabbed++;
			});
		#endif

			pl_debugInfoX = game::funcs::Dvar_RegisterFloat("pl_debugInfoX", 0.0f, -200.0f, 640.0f, game::structs::DVAR_ARCHIVE, "");
			pl_debugInfoY = game::funcs::Dvar_RegisterFloat("pl_debugInfoY", 16.0f, 16.0f, 640.0f, game::structs::DVAR_ARCHIVE, "");

			pl_drawHitsRemaining = game::funcs::Dvar_RegisterBool("pl_drawHitsRemaining", false, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_showRoundSph", false, game::structs::DVAR_ARCHIVE, "");
		#ifdef ILLEGAL_TRACKERS
			pl_dropsGrabbed = game::funcs::Dvar_RegisterBool("pl_dropsGrabbed", false, game::structs::DVAR_ARCHIVE, "");
			pl_drawClaymores = game::funcs::Dvar_RegisterBool("pl_drawClaymores", false, game::structs::DVAR_ARCHIVE, "");
		#endif

			// cg_debugInfoCornerOffset
			dvars::register_sync<game::vec2_t>("cg_debugInfoCornerOffset", []
			{
				const auto x = game::get_dvar_float("pl_debugInfoX");
				const auto y = game::get_dvar_float("pl_debugInfoY");
				return game::vec2_t{ x, y };
			});
		}

	#ifdef ILLEGAL_TRACKERS
		void on_round_start() override
		{
			powerups_grabbed = 0;
		}

		void on_game_init() override
		{
			powerups_grabbed = 0;
		}

		void on_game_shutdown() override
		{
			powerups_grabbed = 0;
		}
	#endif

		void register_settings() override
		{
			static auto* trackers = new settings::Category("tab.trackers");
			settings::register_category(trackers);

			// pluto
			{
				static auto* pluto_sep = new settings::Separator("trackers.plutonium_trackers");
				settings::register_setting(pluto_sep, trackers);

				// reset
				{
					static auto* draw_reset = new settings::Toggle(
						"trackers.reset_black_screen",

						"trackers.reset_black_screen.description",

						"cg_drawReset"
					);
					settings::register_setting(draw_reset, trackers);
				}

				// hunk
				{
					static auto* draw_mem_usage = new settings::Toggle(
						"trackers.memory_usage_hunk_error",

						"trackers.memory_usage_hunk_error.description",

						"cg_drawMemUsage"
					);
					settings::register_setting(draw_mem_usage, trackers);
				}

				// anims
				{
					static auto* draw_anim_usage = new settings::Toggle(
						"trackers.anim_usage",

						"trackers.anim_usage.description",

						"cg_drawAnimInfo"
					);
					settings::register_setting(draw_anim_usage, trackers);
				}

				// entities
				{
					static auto* draw_ent_usage = new settings::Toggle(
						"trackers.entity_usage_g_spawn_error",

						"trackers.entity_usage_g_spawn_error.description",

						"cg_drawEntityUsage"
					);
					settings::register_setting(draw_ent_usage, trackers);
				}

				// variables
				{
					static auto* draw_script_usage = new settings::Toggle(
						"trackers.script_usage_box_error",

						"trackers.script_usage_box_error.description",

						"cg_drawScriptUsage"
					);
					settings::register_setting(draw_script_usage, trackers);
				}

				// velocity
				{
					static auto* velocity = new settings::Toggle(
						"trackers.player_velocity",
						"",
						"cg_drawVelocity"
					);
					settings::register_setting(velocity, trackers);
				}

				// view angles
				{
					static auto* view_angles = new settings::Toggle(
						"trackers.view_angles",
						"trackers.view_angles.description",
						"cg_drawViewAngles"
					);
					settings::register_setting(view_angles, trackers);
				}

				// memtree
				{
					static auto* draw_string_usage = new settings::Slider(
						"trackers.string_usage_memtree_error",

						"trackers.string_usage_memtree_error.description",

						"cg_drawStringUsage"
					);
					settings::register_setting(draw_string_usage, trackers);
				}

				// reset
				{
					static auto* reset_view_angles = new settings::Button(
						"trackers.reset_view_angles",
						"trackers.reset_view_angles.description",
						[] {
							*game::vars::h_viewangle = 0.0f;
						}
					);
					settings::register_setting(reset_view_angles, trackers);
				}
			}

			// plugin
			{
				static auto* ct5_sep = new settings::Separator("trackers.plugin_trackers");
				settings::register_setting(ct5_sep, trackers);

				// disclaimer
				{
					static auto* info = new settings::Text(
						"trackers.info",
						{
							1.0f,
							200.0f / 255.0f,
							55.0f / 255.0f,
							0.85f
						}
					);
					settings::register_setting(info, trackers);
				}

			#ifdef ILLEGAL_TRACKERS
				// drops grabbed counter
				{
					static auto* drops_grabbed = new settings::Toggle(
						"trackers.drops_grabbed",
						"trackers.drops_grabbed.description",
						"pl_dropsGrabbed"
					);
					settings::register_setting(drops_grabbed, trackers);
				}

				// claymores counter
				{
					static auto* claymores = new settings::Toggle(
						"trackers.claymores_counter",
						"trackers.claymores_counter.description",
						"pl_drawClaymores"
					);
					settings::register_setting(claymores, trackers);
				}
			#endif

				// hits remaining estimate
				{
					static auto* hits_remaining = new settings::Toggle(
						"trackers.box_hits_remaining",
						"trackers.box_hits_remaining.description",
						"pl_drawHitsRemaining"
					);
					settings::register_setting(hits_remaining, trackers);
				}

				{
					static auto* round_sph = new settings::Toggle(
						"trackers.round_sph",
						"trackers.round_sph.description",
						"pl_showRoundSph"
					);
					settings::register_setting(round_sph, trackers);
				}
			}

			// cg_draws
			{
				static auto* debug_info_sep = new settings::Separator("trackers.tracker_options");
				settings::register_setting(debug_info_sep, trackers);

				// debug info labels
				{
					static auto* info_labels = new settings::Toggle(
						"trackers.tracker_labels",
						"trackers.tracker_labels.description",
						"cg_drawFPSLabels"
					);
					settings::register_setting(info_labels, trackers);
				}

				// debug info position
				{
					static auto* debug_info_x = new settings::PreciseSlider(
						"trackers.trackers_x_offset",
						"",
						"pl_debugInfoX"
					);
					settings::register_setting(debug_info_x, trackers);

					static auto* debug_info_y = new settings::PreciseSlider(
						"trackers.tracker_y_offset",
						"",
						"pl_debugInfoY"
					);
					settings::register_setting(debug_info_y, trackers);
				}
			}
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::trackers;
		}
	};
}

REGISTER_COMPONENT(components::trackers::component)
