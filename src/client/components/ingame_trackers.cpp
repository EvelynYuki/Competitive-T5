#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/memory.hpp>
#include <utils/string.hpp>

namespace ingame_trackers
{
	namespace
	{
		float draw_g_spawn(float y)
		{
			int num_entities = game::get_num_ents();
			int max_entities = 1024;

			std::string text = game::label_text(std::to_string(num_entities) +
				"/" + std::to_string(max_entities), "g_spawn");

			return game::draw_corner_text(y, text.c_str()) + y;
		}

		float draw_claymores(float y)
		{
			int clays = game::get_claymore_count();
			std::string text = game::label_text(std::to_string(clays),
				"claymores/betties");

			return game::draw_corner_text(y, text.c_str()) + y;
		}

		float draw_frame_time(float y)
		{
			int com_frameTime = *game::Com_FrameTime;

			std::string text = game::label_text(std::to_string(com_frameTime)
				+ "/2147483647", "frame time");

			return game::draw_corner_text(y, text.c_str()) + y;
		}

		float draw_reset(float y)
		{
			int snap_entities = *game::Num_SnapshotEntities;

			// draw entities count
			std::string entities_text = game::label_text(std::to_string(snap_entities)
				+ "/2147483647", "snap_entities");

			y += game::draw_corner_text(y, entities_text.c_str());

			// draw reset estimate
			std::string estimate_text = game::label_text(game::time_til_reset(),
				"time til reset");

			return game::draw_corner_text(y, estimate_text.c_str()) + y;
		}

		float draw_box_error(float y)
		{
			int free_vars = game::get_free_variables();
			int used_vars = VAR_MAX - free_vars;
			int box_hits_left = free_vars / 9.25;

			// draw taken vars
			std::string vars_text = game::label_text(std::to_string(used_vars) +
				"/" + std::to_string(VAR_MAX), "taken vars");

			y += game::draw_corner_text(y, vars_text.c_str());

			// draw hits left
			std::string hits_text = game::label_text(std::to_string(box_hits_left),
				"box hits left");

			return game::draw_corner_text(y, hits_text.c_str()) + y;
		}

		void hk_CG_DrawUpperRightDebugInfo(int localClientNum)
		{
			game::dvar_t* cg_drawFPS = game::GetDvar("cg_drawFPS");
			game::dvar_t* cg_debugInfoCornerOffset = game::GetDvar("cg_debugInfoCornerOffset");
			game::ScreenPlacement* scrPlace = (game::ScreenPlacement*)0xC78E18;
			game::meminfo_t meminfo;
			float y = cg_debugInfoCornerOffset->current.vector[1];

			// vanilla fps counter
			if (cg_drawFPS->current.integer)
			{
				y = game::CG_DrawFPS(localClientNum, scrPlace, y, &meminfo);
			}

			// g_spawn
			if (game::GetDvarInt("cg_drawGSpawn") == 1)
			{
				y = draw_g_spawn(y);
				y += 2.0f; // fix intersecting with other trackers
			}

			// claymore/betties counter
			if (game::GetDvarInt("cg_drawClaymores") == 1)
			{
				y = draw_claymores(y);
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