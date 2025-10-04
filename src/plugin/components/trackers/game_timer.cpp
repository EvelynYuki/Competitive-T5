#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/rendering/renderer.hpp>
#include <components/config/dvars.hpp>

#include <utils/string.hpp>

namespace game_timer
{
    namespace
    {
        void draw_game_timer()
        {
            const auto* draw = dvars::cg_drawGameTimer;
            if (draw && !draw->current.enabled)
            {
                return;
            }

            const auto* dvar_x = dvars::cg_gameTimerX;
            const auto* dvar_y = dvars::cg_gameTimerY;
            const auto* dvar_scale = dvars::cg_gameTimerScale;

            if (!dvar_x || !dvar_y || !dvar_scale)
            {
                return;
            }

            // get the position
            const auto x = dvar_x->current.value;
            const auto y = dvar_y->current.value;
            const auto draw_ms = dvars::cg_drawGameTimerMS->current.enabled;
            
            // get the scale
            const auto scale_value = dvar_scale->current.value;
            const auto scale = scale_value;
            const auto ms_scale = 0.85f * scale_value;

            // get the color
            const auto r = dvars::cg_gameTimerColorR->current.value;
            const auto g = dvars::cg_gameTimerColorG->current.value;
            const auto b = dvars::cg_gameTimerColorB->current.value;
            const float color[4] = { r, g, b, 1.0f };

            // decide if we should draw a shadow
            const bool shadow = dvars::cg_gameTimerShadow->current.enabled;
            constexpr float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.5f };
            constexpr auto shadow_offset = 2.0f;

            // attempt to get the font
            auto* font = game::get_optional_font(dvars::cg_gameTimerFont);
            if (!font)
            {
                return;
            }

            // format the time
            const auto game_time = game::get_formatted_time(draw_ms);
            const auto game_time_ms = "." + game::get_formatted_time_ms(draw_ms);

            // calculate the positions since we will render the milliseconds separately
            const auto time_width = static_cast<int>(
                game::R_TextWidth(game_time.c_str(), INT_MAX, font) * scale
            );
            auto ms_width = static_cast<int>(
                game::R_TextWidth(game_time_ms.c_str(), INT_MAX, font) * ms_scale
            );
            
            if (!draw_ms)
            {
                ms_width = 0;
            }

            const auto total_width = time_width + ms_width;
            const int anchor = dvars::cg_gameTimerAnchor->current.integer;
            auto draw_x = x;

            // factor in the anchor value
            switch (anchor)
            {
            case dvars::AnchorType::LEFT:
                break;

            case dvars::AnchorType::CENTER:
                draw_x = x - total_width / 2.0f;
                break;

            case dvars::AnchorType::RIGHT:
                draw_x = x - total_width;
                break;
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
            if (!draw_ms)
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
            renderer::add(draw_game_timer);
		}
	};
}

REGISTER_COMPONENT(game_timer::component)