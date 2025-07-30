#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>

#include <utils/string.hpp>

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

            const game::dvar_s* dvar_x = game::GetDvar("cg_gameTimerX");
            const game::dvar_s* dvar_y = game::GetDvar("cg_gameTimerY");
            const game::dvar_s* dvar_scale = game::GetDvar("cg_gameTimerScale");

            if (!dvar_x || !dvar_y || !dvar_scale)
            {
                return;
            }

            // get the position
            const float x = static_cast<float>(dvar_x->current.integer);
            const float y = static_cast<float>(dvar_y->current.integer);
            
            // get the scale
            const float scale_value = dvar_scale->current.value;
            const float scale = scale_value;
            const float ms_scale = 0.85f * scale_value;

            // get the color
            const float r = static_cast<float>(game::GetDvarFloat("cg_gameTimerColorR"));
            const float g = static_cast<float>(game::GetDvarFloat("cg_gameTimerColorG"));
            const float b = static_cast<float>(game::GetDvarFloat("cg_gameTimerColorB"));
            const float color[4] = { r, g, b, 1.0f };

            // decide if we should draw a shadow
            const bool shadow = game::GetDvarInt("cg_gameTimerShadow") == 1;
            constexpr float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.5f };
            constexpr float shadow_offset = 2.0f;

            // attempt to get the font
            game::Font_s* font = game::get_optional_font("cg_gameTimerFont");
            if (!font)
            {
                return;
            }

            // format the time
            const std::string game_time = game::level_time_str();
            const std::string game_time_ms = "." + game::level_time_ms_str();

            // calculate the positions since we will render the milliseconds separately
            const int time_width = static_cast<int>(
                game::R_TextWidth(game_time.c_str(), INT_MAX, font) * scale
            );
            int ms_width = static_cast<int>(
                game::R_TextWidth(game_time_ms.c_str(), INT_MAX, font) * ms_scale
            );
            
            if (game::GetDvarInt("cg_gameTimerMs") == 0)
            {
                ms_width = 0;
            }

            const int total_width = time_width + ms_width;
            const char* anchor = game::GetDvarString("cg_gameTimerAnchor");
            float draw_x = x;

            // factor in the anchor value
            if (utils::string::compare(anchor, "Right"))
            {
                draw_x = x - total_width;
            }
            else if (utils::string::compare(anchor, "Center"))
            {
                draw_x = x - total_width / 2.0f;
            }

            // draw game time
            if (shadow)
            {
                game::R_AddCmdDrawText(
                    game_time.c_str(),
                    INT_MAX,
                    font,
                    draw_x + shadow_offset,
                    y * scale + shadow_offset,
                    scale,
                    scale,
                    0.0,
                    shadow_color,
                    0
                );
            }

            game::R_AddCmdDrawText(
                game_time.c_str(),
                INT_MAX,
                font,
                draw_x,
                y * scale,
                scale,
                scale,
                0.0,
                color,
                0
            );

            // draw ms
            if (game::GetDvarInt("cg_gameTimerMs") == 0)
            {
                return;
            }

            if (shadow)
            {
                game::R_AddCmdDrawText(
                    game_time_ms.c_str(),
                    INT_MAX,
                    font,
                    draw_x + time_width + shadow_offset,
                    y * scale - 1 + shadow_offset,
                    ms_scale,
                    ms_scale,
                    0.0,
                    shadow_color,
                    0
                );
            }

            game::R_AddCmdDrawText(
                game_time_ms.c_str(),
                INT_MAX,
                font,
                draw_x + time_width,
                y * scale - 1,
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
		void on_startup() override
		{
            t5m::scheduler::loop(draw_game_timer, t5m::scheduler::renderer);
		}
	};
}

REGISTER_COMPONENT(game_timer::component)