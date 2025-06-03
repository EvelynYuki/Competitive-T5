#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/memory.hpp>
#include <utils/string.hpp>

namespace ingame_trackers
{
	namespace
	{
		float get_scale()
		{
			int r_mode = game::GetDvarInt("r_mode");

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

				default: return 1.7f; // this scale looks the best
			}
		}
		
		float draw_clays(float x, float y, float scale, float color[4])
		{
			int clays = game::get_claymore_count();

#if T5M_DEBUG == 2
			clays = 100;
#endif

			y += 13.5f;
			std::string clays_text = game::label_text(std::to_string(clays),
				"clays/betties");
			game::draw_centered_text(clays_text.c_str(), game::smallDevFont,
				x, y, scale, color, false);

			return y;
		}

		float draw_box_error(float x, float y, float scale, float color[4])
		{
			int free_vars = game::get_free_variables();
			int used_vars = VAR_MAX - free_vars;
			int box_hits_left = free_vars / 9.25;

#if T5M_DEBUG == 2
			taken_vars = VAR_MAX;
			box_hits_left = 99999;
#endif

			std::string vars_text = game::label_text(std::to_string(used_vars) +
				"/" + std::to_string(VAR_MAX), "taken vars");
			std::string hits_text = game::label_text(std::to_string(box_hits_left),
				"box hits left");

			y += 13.5f;
			game::draw_centered_text(vars_text.c_str(), game::smallDevFont,
				x, y, scale, color, false);

			y += 13.5f;
			game::draw_centered_text(hits_text.c_str(), game::smallDevFont,
				x, y, scale, color, false);

			return y;
		}

		float draw_reset_tracker(float x, float y, float scale, float color[4])
		{
			int snap_entities = *game::Num_SnapshotEntities;

#if T5M_DEBUG == 2
			snap_entities = 2147483647;
#endif

			// entity counter
			y += 13.5f;
			std::string entities_text = game::label_text(std::to_string(snap_entities)
				+ "/2147483647", "snap_entities");
			game::draw_centered_text(entities_text.c_str(), game::smallDevFont,
				x, y, scale, color, false);

			// reset time estimate
			y += 13.5f;
			std::string estimate_text = game::label_text(game::time_til_reset(),
				"time til reset");
			game::draw_centered_text(estimate_text.c_str(), game::smallDevFont,
				x, y, scale, color, false);

			return y;
		}

		float draw_g_spawn(float x, float y, float scale, float color[4])
		{
			int num_entities = game::get_num_ents();
			int max_entities = 1024;

#if T5M_DEBUG == 2
			num_entities = max_entities;
#endif

			y += 13.5f;
			std::string g_spawn_text = game::label_text(std::to_string(num_entities) +
				"/" + std::to_string(max_entities), "g_spawn");
			game::draw_centered_text(g_spawn_text.c_str(), game::smallDevFont,
				x, y, scale, color, false);

			return y;
		}

		float draw_frame_time(float x, float y, float scale, float color[4])
		{
			int com_frameTime = *game::Com_FrameTime;

#if T5M_DEBUG == 2
			com_frameTime = 2147483647;
#endif

			// set the text
			y += 13.5f;
			std::string frame_time_text = game::label_text(std::to_string(com_frameTime)
				+ "/2147483647", "frame time");
			game::draw_centered_text(frame_time_text.c_str(), game::smallDevFont,
				x, y, scale, color, false);

			return y;
		}

		void draw_debug_info()
		{
			const float* cg_debugInfoCornerOffset = game::GetDvar("cg_debugInfoCornerOffset")->current.vector;
			float corner_offset_x = cg_debugInfoCornerOffset[0];
			float corner_offset_y = cg_debugInfoCornerOffset[1];

			float x = (*game::WindowWidth - 5) + corner_offset_x;
			float y = corner_offset_y + 3;
			float scale = get_scale();
			float color[4] = { 1.0f, 1.0f, 1.0f, 0.8f };

			// move this down when fps is being drawn
			int cg_drawFPS = game::GetDvarInt("cg_drawFPS");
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
			if (game::GetDvarInt("cg_drawGSpawn") == 1)
			{
				y = draw_g_spawn(x, y, scale, color);
				y += 2;
			}
			
			// claymore/betties counter
			if (game::GetDvarInt("cg_drawClaymores") == 1)
			{
				y = draw_clays(x, y, scale, color);
			}

			// frame time tracker
			if (game::GetDvarInt("cg_drawFrameTime") == 1)
			{
				y = draw_frame_time(x, y, scale, color);
			}

			// reset tracker
			if (game::GetDvarInt("cg_drawReset") == 1)
			{
				y = draw_reset_tracker(x, y, scale, color);
			}

			// box error tracker
			if (game::GetDvarInt("cg_drawBoxError") == 1)
			{
				y = draw_box_error(x, y, scale, color);
			}
		}

		float test_draw(game::ScreenPlacement* scrPlace, float y)
		{
			const char* label = "label";
			const char* string = "string";

			game::dvar_t* cg_debugInfoCornerOffset = game::GetDvar("cg_debugInfoCornerOffset");
			float color[4] = { 1.0f, 1.0f, 1.0f, 0.8f };

			float farRight = (float)(scrPlace->virtualViewableMax[0] - scrPlace->virtualViewableMin[0])
				+ cg_debugInfoCornerOffset->current.value;

			return game::CG_CornerDebugPrint(farRight, y, string, label) + y;
		}

		void hk_CG_DrawUpperRightDebugInfo(int localClientNum)
		{
			game::dvar_t* cg_drawFPS = game::GetDvar("cg_drawFPS");
			game::dvar_t* cg_debugInfoCornerOffset = game::GetDvar("cg_debugInfoCornerOffset");
			game::ScreenPlacement* scrPlaceFull = (game::ScreenPlacement*)0xC78E18;
			game::meminfo_t meminfo;
			
			// global y
			float y = cg_debugInfoCornerOffset->current.vector[1];

			if (cg_drawFPS->current.integer)
			{
				y = game::CG_DrawFPS(localClientNum, scrPlaceFull, y, &meminfo);
			}

			y = test_draw(scrPlaceFull, y);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			Detours::X86::DetourFunction(0x5BF0F0, (uintptr_t)hk_CG_DrawUpperRightDebugInfo);
		}
	};
}

REGISTER_COMPONENT(ingame_trackers::component)