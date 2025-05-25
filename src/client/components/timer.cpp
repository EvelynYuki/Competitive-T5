#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/string.hpp>

// over all timer
namespace timer
{
	namespace
	{
		void draw_timer()
		{
			if (game::Dvar_GetInt("cg_drawTimer") == 0)
			{
				return;
			}

			game::dvar_s* dvar_x = game::Dvar_FindVar("cg_gameTimerX");
			game::dvar_s* dvar_y = game::Dvar_FindVar("cg_gameTimerY");

			const char* font_name = "fonts/bigDevFont";
			const float x = dvar_x->current.value;
			const float y = dvar_y->current.value;
			float scale = 1.0f;
			float color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
			game::Font_s* font = game::R_RegisterFont(font_name, 1);

			if (!font)
			{
				throw std::runtime_error("Font \"" + std::string(font_name) + "\" was invalid.");
			}

			std::string time = game::get_level_time_str();
			std::string ms = "." + game::get_level_time_ms_str();
			int time_width = game::GetStringWidth(time.c_str(), std::numeric_limits<int>::max(), font);

			// draw total time
			game::R_AddCmdDrawText(
				time.c_str(),
				std::numeric_limits<int>::max(),
				font,
				x,
				y * scale,
				scale,
				scale,
				0.0,
				color,
				0
			);

			// draw milliseconds
			game::R_AddCmdDrawText(
				ms.c_str(),
				std::numeric_limits<int>::max(),
				font,
				x + time_width,
				(y - 1) * scale,
				0.85f,
				0.85f,
				0.0,
				color,
				0
			);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			scheduler::loop(draw_timer, scheduler::renderer);
		}
	};
}

REGISTER_COMPONENT(timer::component)