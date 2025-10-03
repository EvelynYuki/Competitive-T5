#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/monitors/sound_monitor.hpp>
#include <components/config/dvars.hpp>

#include <utils/hook.hpp>

namespace debug_info
{
	utils::hook::detour debug_info_hook;

	namespace
	{
		int drops_grabbed = 0;
		int max_velocity_reached = 0;

		void add_drop_listeners()
		{
			// on round starts, just clear the list automatically
			sound_monitor::add_listener("mus_zombie_round_start", []
			{
				drops_grabbed = 0;
			});

			// drops picked up
			sound_monitor::add_listener("zmb_powerup_grabbed", []
			{
				drops_grabbed++;
			});
		}

		float draw_gspawn(float y)
		{
			static char buffer[128];
			const int num_entities = game::get_num_ents();

			// max is 1024
			snprintf(buffer, sizeof(buffer), "%d/1024", num_entities);
			y += game::draw_corner_text(y, game::label_text(buffer, "gspawn"));

			return y;
		}

		float draw_black_screen(const float y)
		{
			const char* time_remaining = game::get_blackscreen_estimate();
			return game::draw_corner_text(
				y, game::label_text(time_remaining, "black screen in")
			) + y;
		}

		float draw_reset(const float y)
		{
			return game::draw_corner_text(y,
				game::label_text(game::get_reset_estimate(), "time til reset")) + y;
		}

		// todo: fix incrementing with non claymores
		float draw_claymores(float y)
		{
			static char buffer[128];
			const int clays = game::get_claymore_count();

			snprintf(buffer, sizeof(buffer), "%d", clays);
			y += game::draw_corner_text(y, game::label_text(buffer, "claymores"));

			return y;
		}

		float draw_box_error(float y)
		{
			static char vars_text[128];
			static char hits_text[128];

			const int free_vars = game::get_free_variables();
			const int used_vars = VAR_MAX - free_vars;
			const int box_hits_left = static_cast<int>(free_vars / 9.25);

			// current variables
			snprintf(vars_text, sizeof(vars_text), "%d/%d", used_vars, VAR_MAX);
			y += game::draw_corner_text(y, 
				game::label_text(vars_text, "taken vars")
			);

			// hits left estimate
			snprintf(hits_text, sizeof(hits_text), "%d", box_hits_left);
			y += game::draw_corner_text(y, 
				game::label_text(hits_text, "box hits left")
			);

			return y;
		}

		float draw_drops_grabbed(const float y)
		{
			static char drops[32];
			snprintf(drops, sizeof(drops), "%d", drops_grabbed);
			return game::draw_corner_text(y, 
				game::label_text(drops, "drops grabbed")
			) + y;
		}

		float draw_velocity(const float y)
		{
			const float velo_raw = *reinterpret_cast<float*>(0x1A53900);
			const int velo_whole = static_cast<int>(velo_raw);

			if (velo_whole > max_velocity_reached)
			{
				max_velocity_reached = velo_whole;
			}

			static char velocity[512];
			snprintf(velocity, sizeof(velocity), "%d/%d", velo_whole, max_velocity_reached);
			return game::draw_corner_text(y,
				game::label_text(velocity, "velocity")
			) + y;
		}

		void debug_info_stub(int localClientNum)
		{
			const game::ScreenPlacement* scrPlace =
				reinterpret_cast<game::ScreenPlacement*>(0xC78E18);
			game::meminfo_t meminfo;
			float y = game::cg_debugInfoCornerOffset->current.vector[1];

			// vanilla fps counter
			if (game::cg_drawFPS->current.integer)
			{
				y = game::CG_DrawFPS(localClientNum, scrPlace, y, &meminfo);
			}

			// black screen tracker
			if (dvars::cg_drawBlackScreen->current.enabled)
			{
				y = draw_black_screen(y);
			}

			// reset tracker
			if (dvars::cg_drawReset->current.enabled)
			{
				y = draw_reset(y);
			}

			// box error tracker
			if (dvars::cg_drawBoxError->current.enabled)
			{
				y = draw_box_error(y);
			}

			// drops grabbed tracker
			if (dvars::cg_drawDropsGrabbed->current.enabled)
			{
				y = draw_drops_grabbed(y);
			}

			// g_spawn
			if (dvars::cg_drawGSpawn->current.enabled)
			{
				y = draw_gspawn(y);
			}

			// claymore/betties counter
			if (dvars::cg_drawClaymores->current.enabled)
			{
				y = draw_claymores(y);
			}

			// velocity value
			if (dvars::cg_drawVelocity->current.enabled)
			{
				y = draw_velocity(y);
			}
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			add_drop_listeners();
			debug_info_hook.create(0x5BF0F0, debug_info_stub);
		}

		void on_map_init() override
		{
			// doesn't matter if we do this on shutdown
			// in fact its probably better we use on_map_init
			// since this factors in fast_restart usages
			max_velocity_reached = 0;
		}
	};
}

REGISTER_COMPONENT(debug_info::component)