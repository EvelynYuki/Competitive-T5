#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/string.hpp>

// game timer
namespace timer
{
    namespace
    {
        void draw_timer()
        {
            if (game::GetDvarInt("cg_drawTimer") == 0)
            {
                return;
            }

            game::dvar_t* dvar_x = game::GetDvar("cg_timerX");
            game::dvar_t* dvar_y = game::GetDvar("cg_timerY");
            game::dvar_t* dvar_scale = game::GetDvar("cg_timerScale");
            float scale_value = dvar_scale->current.value;

            float base_x = dvar_x->current.integer;
            float base_y = dvar_y->current.integer;
            float scale = scale_value;
            float ms_scale = 0.85f * scale_value;
            float color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

            game::Font_s* font = game::fonts::bigDevFont;
            if (!font)
            {
                return;
            }

            // separate these
            std::string time_text = game::level_time_str();
            std::string ms_text = "." + game::level_time_ms_str();

            // calculate the width of each part
            int time_width = static_cast<int>(game::R_TextWidth(time_text.c_str(),
                std::numeric_limits<int>::max(), font) * scale);
            int ms_width = static_cast<int>(game::R_TextWidth(ms_text.c_str(),
                std::numeric_limits<int>::max(), font) * ms_scale);
            float total_width = time_width + ms_width;

            // update x based on the orientation dvar
            const char* orientation = game::GetDvarString("cg_timerOrientation");
            float draw_x = base_x; // default left aligned
            if (utils::string::compare(orientation, "right"))
            {
                draw_x = base_x - (time_width + ms_width);
            }
            else if (utils::string::compare(orientation, "center"))
            {
                draw_x = base_x - (total_width / 2.0f);
            }

            // Draw the time text.
            game::R_AddCmdDrawText(
                time_text.c_str(),
                std::numeric_limits<int>::max(),
                font,
                draw_x,
                base_y * scale,
                scale,
                scale,
                0.0,
                color,
                0
            );

            // Draw the milliseconds right after the time text.
            float ms_draw_x = draw_x + time_width;
            game::R_AddCmdDrawText(
                ms_text.c_str(),
                std::numeric_limits<int>::max(),
                font,
                ms_draw_x,
                (base_y - 1) * scale,
                ms_scale,
                ms_scale,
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