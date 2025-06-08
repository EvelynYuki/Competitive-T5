#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/string.hpp>

// game timer
namespace game_timer
{
    namespace
    {
        void draw_game_timer()
        {
            if (game::GetDvarInt("cg_drawGameTimer") == 0)
            {
                return;
            }

            game::dvar_s* dvar_x = game::GetDvar("cg_gameTimerX");
            game::dvar_s* dvar_y = game::GetDvar("cg_gameTimerY");
            game::dvar_s* dvar_scale = game::GetDvar("cg_gameTimerScale");

            if (!dvar_x || !dvar_y || !dvar_scale)
            {
                return;
            }

            // get the position
            float scale_value = dvar_scale->current.value;
            float base_x = dvar_x->current.integer;
            float base_y = dvar_y->current.integer;
            float scale = scale_value;
            float ms_scale = 0.85f * scale_value;

            // get the color
            float r = game::GetDvarFloat("cg_gameTimerColorR");
            float g = game::GetDvarFloat("cg_gameTimerColorG");
            float b = game::GetDvarFloat("cg_gameTimerColorB");
            float color[4] = { r, g, b, 1.0f };

            // get if we should draw a shadow
            bool shadow = game::GetDvarInt("cg_gameTimerShadow") == 1;
            float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.5f };
            float shadow_offset = 1.7f;

            // attempt to get the font
            game::Font_s* font = game::get_optional_font("cg_gameTimerFont");
            if (!font)
            {
                return;
            }

            // format the time
            std::string time_text = game::level_time_str();
            std::string ms_text = "." + game::level_time_ms_str();

            // calculate the positions since we will render the milliseconds separately
            int time_width = static_cast<int>(game::R_TextWidth(time_text.c_str(),
                std::numeric_limits<int>::max(), font) * scale);
            int ms_width = static_cast<int>(game::R_TextWidth(ms_text.c_str(),
                std::numeric_limits<int>::max(), font) * ms_scale);
            float total_width = time_width + ms_width;

            // update x based on the anchor dvar
            const char* anchor = game::GetDvarString("cg_gameTimerAnchor");
            float draw_x = base_x; // default left aligned
            if (utils::string::compare(anchor, "Right"))
            {
                draw_x = base_x - (time_width + ms_width);
            }
            else if (utils::string::compare(anchor, "Center"))
            {
                draw_x = base_x - (total_width / 2.0f);
            }

            // finally draw the game timer
            if (shadow)
            {
                game::R_AddCmdDrawText(
                    time_text.c_str(),
                    std::numeric_limits<int>::max(),
                    font,
                    draw_x + shadow_offset,
                    (base_y * scale) + shadow_offset,
                    scale,
                    scale,
                    0.0,
                    shadow_color,
                    0
                );
            }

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

            // milliseconds, slightly smaller
            float ms_draw_x = draw_x + time_width;
            if (shadow)
            {
                game::R_AddCmdDrawText(
                    ms_text.c_str(),
                    std::numeric_limits<int>::max(),
                    font,
                    ms_draw_x + shadow_offset,
                    (base_y * scale) - 1 + shadow_offset,
                    ms_scale,
                    ms_scale,
                    0.0,
                    shadow_color,
                    0
                );
            }

            game::R_AddCmdDrawText(
                ms_text.c_str(),
                std::numeric_limits<int>::max(),
                font,
                ms_draw_x,
                (base_y * scale) - 1,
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
			scheduler::loop(draw_game_timer, scheduler::renderer);
		}
	};
}

REGISTER_COMPONENT(game_timer::component)