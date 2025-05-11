#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "component/scheduler.hpp"

#include <utils/memory.hpp>

namespace box_error_tracker
{
	namespace
	{
		void draw_box_error(const char* font, float x, float y, float scale, float color[4])
		{
			// read values from the game
			int free_vars = game::get_free_variables();
			int taken_vars = 65533 - free_vars;
			int box_hits_left = free_vars / 9.25;

			char buf[128];
			sprintf(buf, "taken vars: %d/65533", 65533 - game::get_free_variables());
			game::draw_text(buf, font, x, y, scale, color, false);
			sprintf(buf, "box hits left: %d", int(game::get_free_variables() / 9.25f));
			game::draw_text(buf, font, x, y + 12, scale, color, false);
		}

		void draw_debug_info()
		{
			// get the dvar value that controls the offset of the top right text
			auto value = game::Dvar_FindVar("cg_debugInfoCornerOffset")->current.vector;
			float offsetX = value[0];
			float offsetY = value[1];

			// setup our positioning
			const char* font = "fonts/smallDevFont";
			float x = (*game::WindowWidth - 259.0f) + offsetX;
			float y = offsetY;
			float scale = 1.2f;
			float color[4] = { 1.0f, 1.0f, 1.0f, 0.9f };

			// move this down when fps is being drawn
			int cg_drawFPS = game::Dvar_GetInt("cg_drawFPS");
			if (cg_drawFPS == 1)
			{
				y += 45;
			}
			else if (cg_drawFPS > 1)
			{
				y += 170;
			}

			// box error tracker
			if (game::Dvar_GetInt("cg_drawBoxError") == 1)
			{
				draw_box_error(font, x, y, scale, color);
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