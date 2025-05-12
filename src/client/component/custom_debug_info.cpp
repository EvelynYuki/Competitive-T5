#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "component/scheduler.hpp"

#include <utils/memory.hpp>
#include <utils/string.hpp>

namespace box_error_tracker
{
	namespace
	{
		float get_scale()
		{
			int r_mode = game::Dvar_GetInt("r_mode");

			switch (r_mode)
			{
				case 0: return 1.0f;  // 800x600
				case 1: return 1.2f;  // 1024x768
				case 2: return 1.4f;  // 1152x864
				case 3: return 1.1f;  // 1176x664
				case 4: return 1.2f;  // 1280x720
				case 5: return 1.2f;  // 1280x768
				case 6: return 1.3f;  // 1280x800
				case 7: return 1.5f;  // 1280x960
				case 8: return 1.7f;  // 1280x1024
				case 9: return 1.2f;  // 1360x768
				case 10: return 1.2f; // 1366x768
				case 11: return 1.4f; // 1400x1050
				case 12: return 1.4f; // 1440x900
				case 13: return 1.5f; // 1600x900
				case 14: return 1.6f; // 1680x1050
				case 15: return 1.7f; // 1768x992
				case 16: return 1.7f; // 1920x1080

				default: return 1.2f; // this scale looks the best
			}
		}

		float draw_box_error(const char* font, float x, float y, float scale, float color[4])
		{
			int free_vars = game::get_free_variables();
			int taken_vars = 65533 - free_vars;
			int box_hits_left = free_vars / 9.25;

#if T5M_DEBUG == 2
			taken_vars = 65533;
			box_hits_left = 99999;
#endif

			std::string taken_vars_str = "taken vars: " + std::to_string(taken_vars) + "/65533";
			std::string hits_left_str = "box hits left: " + std::to_string(box_hits_left);

			float taken_width = game::get_str_width(taken_vars_str.c_str(), scale);
			float hits_left_width = game::get_str_width(hits_left_str.c_str(), scale);

			y += 13.5f;
			game::draw_text(taken_vars_str.c_str(), font, x - taken_width, y, scale, color, false);
			
			y += 13.5f;
			game::draw_text(hits_left_str.c_str(), font, x - hits_left_width, y, scale, color, false);

			return y;
		}

		float draw_reset_tracker(const char* font, float x, float y, float scale, float color[4])
		{
			// read entity values from game
			int num_snapshotEntities = *game::NumSnapshotEntities;
			int g_currentEntities = *game::G_CurrentEntities;

#if T5M_DEBUG == 2
			num_snapshotEntities = 2147483647;
#endif

			// entity counter
			std::string reset_value = "snap_entities: " + std::to_string(num_snapshotEntities) + "/2147483647";
			const char* entities_text = reset_value.c_str();
			float entities_width = game::get_str_width(entities_text, scale);
			y += 13.5f;
			game::draw_text(entities_text, font, x - entities_width, y, scale, color, false);

			// total time til reset estimate
			if (g_currentEntities != 0)
			{
				int total_seconds = ((0x7fffffff - num_snapshotEntities) / 0x14) / g_currentEntities;
				int hours = total_seconds / 3600;
				int minutes = (total_seconds / 60) % 60;
				int seconds = total_seconds % 60;

				std::ostringstream oss;
				oss << "time til reset: "
					<< std::setw(2) << std::setfill('0') << hours << ":"
					<< std::setw(2) << std::setfill('0') << minutes << ":"
					<< std::setw(2) << std::setfill('0') << seconds;
				std::string time_til_reset = oss.str();

#if T5M_DEBUG == 2
				time_til_reset = "time til reset: 999:99:99";
#endif

				// set the text
				const char* estimate_text = time_til_reset.c_str();

				// calculate the width
				int estimate_width = game::get_str_width(estimate_text, scale);

				// draw the value
				y += 13.5f;
				game::draw_text(estimate_text, font, x - estimate_width, y, scale, color, false);
			}

			return y;
		}

		float draw_g_spawn(const char* font, float x, float y, float scale, float color[4])
		{
			int g_entities = *game::G_EntitiesAllocated;

#if T5M_DEBUG == 2
			g_entities = 1022;
#endif

			// set the text
			std::string g_spawn = "num_entities: " + std::to_string(g_entities) + "/1022";
			const char* g_spawn_text = g_spawn.c_str();

			// calculate the width
			float g_spawn_width = game::get_str_width(g_spawn_text, scale);

			// draw the value
			y += 13.5f;
			game::draw_text(g_spawn_text, font, x - g_spawn_width, y, scale, color, false);

			return y;
		}

		float draw_frame_time(const char* font, float x, float y, float scale, float color[4])
		{
			int com_frameTime = *game::Com_FrameTime;

#if T5M_DEBUG == 2
			com_frameTime = 2147483647;
#endif

			// set the text
			std::string black_screen = "com_frameTime: " + std::to_string(com_frameTime) + "/2147483647";
			const char* black_screen_text = black_screen.c_str();

			// calculate the width
			float black_screen_width = game::get_str_width(black_screen_text, scale);

			// draw the value
			y += 13.5f;
			game::draw_text(black_screen_text, font, x - black_screen_width, y, scale, color, false);

			return y;
		}

		void draw_debug_info()
		{
			const float* cg_debugInfoCornerOffset = game::Dvar_FindVar("cg_debugInfoCornerOffset")->current.vector;
			float corner_offset_x = cg_debugInfoCornerOffset[0];
			float corner_offset_y = cg_debugInfoCornerOffset[1];

			float x = (*game::WindowWidth - 5) + corner_offset_x;
			float y = corner_offset_y;
			float scale = get_scale();
			
			const char* font = "fonts/smallDevFont";
			float color[4] = { 1.0f, 1.0f, 1.0f, 0.8f };

			// move this down when fps is being drawn
			int cg_drawFPS = game::Dvar_GetInt("cg_drawFPS");
			if (cg_drawFPS == 1)
			{
				y += 30;
			}
			else if (cg_drawFPS > 1)
			{
				y += 155;
			}
			else
			{
				// just so its not on the very top of the screen
				y += 2;
			}

			// g spawn tracker
			if (game::Dvar_GetInt("cg_drawGSpawn") == 1)
			{
				y = draw_g_spawn(font, x, y, scale, color);
				y += 2;
			}

			// frame time tracker
			if (game::Dvar_GetInt("cg_drawFrameTime") == 1)
			{
				y = draw_frame_time(font, x, y, scale, color);
			}

			// reset tracker
			if (game::Dvar_GetInt("cg_drawReset") == 1)
			{
				y = draw_reset_tracker(font, x, y, scale, color);
			}

			// box error tracker
			if (game::Dvar_GetInt("cg_drawBoxError") == 1)
			{
				y = draw_box_error(font, x, y, scale, color);
			}
		}
	}

	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			scheduler::loop(draw_debug_info, scheduler::debug_info_renderer);
		}
	};
}

REGISTER_COMPONENT(box_error_tracker::component)