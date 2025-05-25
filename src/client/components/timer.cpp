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
            if (game::GetDvarInt("cg_drawTimer") == 0)
            {
                return;
            }

            game::dvar_t* dvar_x = game::GetDvar("cg_timerX");
            game::dvar_t* dvar_y = game::GetDvar("cg_timerY");

            const char* font_name = "fonts/bigDevFont";
            float base_x = dvar_x->value.integer;
            float base_y = dvar_y->value.integer;
            float scale = 1.0f;
            float ms_scale = 0.85f;
            float color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
            game::Font_s* font = game::R_RegisterFont(font_name, 1);

            if (!font)
            {
                throw std::runtime_error("Font \"" + std::string(font_name) + "\" was invalid.");
            }

            // separate these
            std::string time_text = game::get_level_time_str();
            std::string ms_text = "." + game::get_level_time_ms_str();

            // calculate the width of each part
            int time_width = game::GetStringWidth(time_text.c_str(), std::numeric_limits<int>::max(), font);
            int ms_width = game::get_str_width(ms_text.c_str(), ms_scale);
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