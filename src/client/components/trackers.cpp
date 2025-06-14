#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"
#include "sound_monitor.hpp"

namespace ingame_trackers
{
	namespace
	{
		int m_DropsSpawned = 0;
		int m_DropsGrabbed = 0;

		void add_drop_listeners()
		{
			// on round starts, just clear the list automatically
			sound_monitor::add_listener("mus_zombie_round_start", []()
			{
				m_DropsSpawned = 0;
				m_DropsGrabbed = 0;
			});

			// drops spawned
			sound_monitor::add_listener("zmb_spawn_powerup", []()
			{
				m_DropsSpawned++;
			});

			// drops picked up
			sound_monitor::add_listener("zmb_powerup_grabbed", []()
			{
				m_DropsGrabbed++;
			});
		}

		float draw_gspawn(float y)
		{
			static char buffer[64];
			int num_entities = game::get_num_ents();

#if T5M_DEBUG == 2
			num_entities = 1024;
#endif

			// max is 1024
			snprintf(buffer, sizeof(buffer), "%d/1024", num_entities);
			y += game::draw_corner_text(y, game::label_text(buffer, "gspawn"));

			return y;
		}

		// todo: fix incrementing with non claymores
		float draw_claymores(float y)
		{
			static char buffer[32];
			int clays = game::get_claymore_count();

#if T5M_DEBUG == 2
			clays = 1000;
#endif

			snprintf(buffer, sizeof(buffer), "%d", clays);
			y += game::draw_corner_text(y, game::label_text(buffer, "claymores"));

			return y;
		}

		float draw_frame_time(float y)
		{
			const char* time_remaining = game::get_blackscreen_estimate();
			y += game::draw_corner_text(y, game::label_text(time_remaining, "black screen"));
			return y;
		}

		float draw_box_error(float y)
		{
			static char vars_text[32];
			static char hits_text[32];

			int free_vars = game::get_free_variables();
			int used_vars = VAR_MAX - free_vars;
			int box_hits_left = static_cast<int>(free_vars / 9.25);

			// current variables
			snprintf(vars_text, sizeof(vars_text), "%d/%d", used_vars, VAR_MAX);
			y += game::draw_corner_text(y, game::label_text(vars_text, "taken vars"));

			// hits left estimate
			snprintf(hits_text, sizeof(hits_text), "%d", box_hits_left);
			y += game::draw_corner_text(y, game::label_text(hits_text, "box hits left"));

			return y;
		}

		float draw_reset(float y)
		{
			return game::draw_corner_text(y,
				game::label_text(game::get_reset_estimate(), "time til reset")) + y;
		}

		float draw_drops_spawned(float y)
		{
			static char drops_spawned[32];
			snprintf(drops_spawned, sizeof(drops_spawned), "%d", m_DropsSpawned);
			return game::draw_corner_text(y, game::label_text(drops_spawned, "drops spawned")) + y;
		}

		float draw_drops_grabbed(float y)
		{
			static char drops_grabbed[32];
			snprintf(drops_grabbed, sizeof(drops_grabbed), "%d", m_DropsGrabbed);
			return game::draw_corner_text(y, game::label_text(drops_grabbed, "drops grabbed")) + y;
		}

		void hk_CG_DrawUpperRightDebugInfo(int localClientNum)
		{
			game::ScreenPlacement* scrPlace = (game::ScreenPlacement*)0xC78E18;
			game::meminfo_t meminfo;
			float y = cg_debugInfoCornerOffset->current.vector[1];

			// vanilla fps counter
			if (cg_drawFPS->current.integer)
			{
				y = game::CG_DrawFPS(localClientNum, scrPlace, y, &meminfo);
			}

			// frame time tracker
			if (game::GetDvarInt("cg_drawFrameTime") == 1)
			{
				y = draw_frame_time(y);
			}

			// reset tracker
			if (game::GetDvarInt("cg_drawReset") == 1)
			{
				y = draw_reset(y);
			}

			// box error tracker
			if (game::GetDvarInt("cg_drawBoxError") == 1)
			{
				y = draw_box_error(y);
			}

			// drops spawned tracker
			if (game::GetDvarInt("cg_drawDropsSpawned") == 1)
			{
				y = draw_drops_spawned(y);
			}

			// drops grabbed tracker
			if (game::GetDvarInt("cg_drawDropsGrabbed") == 1)
			{
				y = draw_drops_grabbed(y);
			}

			// g_spawn
			if (game::GetDvarInt("cg_drawGSpawn") == 1)
			{
				y = draw_gspawn(y);
			}

			// claymore/betties counter
			if (game::GetDvarInt("cg_drawClaymores") == 1)
			{
				y = draw_claymores(y);
			}
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			add_drop_listeners();

			// hook top right drawing function
			Detours::X86::DetourFunction(
				0x5BF0F0,
				(uintptr_t)hk_CG_DrawUpperRightDebugInfo
			);
		}
	};
}

REGISTER_COMPONENT(ingame_trackers::component)