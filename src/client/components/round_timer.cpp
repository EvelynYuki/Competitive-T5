#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/string.hpp>

// round timer
namespace round_timer
{
    namespace
    {
        int last_round_change = -1;   // stores the last round change value
        int change_count = 0;         // round changes counter, i assume thats the round number alpha
        bool first_round = true;      // flag for round 1 specifics
        bool force_paused = false;    // for our own pause events (e.g. between rounds)
        int seconds = 0;              // total seconds elapsed
        int last_level_time = 0;

        std::chrono::steady_clock::time_point last_update = std::chrono::steady_clock::now();

        std::string get_round_time()
        {
            int secs = seconds;

            if (secs == 0)
            {
                return "0";
            }

            auto round_time = static_cast<int64_t>(secs) * 500000LL;
            auto ms_val = round_time / 10000;

            int hours = static_cast<int>(ms_val / (1000 * 60 * 60));
            int minutes = static_cast<int>((ms_val % (1000 * 60 * 60)) / (1000 * 60));
            int seconds_val = static_cast<int>((ms_val % (1000 * 60)) / 1000);

            char buffer[16];
            if (hours > 0)
            {
                sprintf_s(buffer, "%d:%02d:%02d", hours, minutes, seconds_val);
            }
            else if (minutes > 0)
            {
                sprintf_s(buffer, "%d:%02d", minutes, seconds_val);
            }
            else
            {
                sprintf_s(buffer, "%d", seconds_val);
            }

            return std::string(buffer);
        }

        std::string get_round_ms()
        {
            int secs = seconds;

            if (secs == 0)
            {
                return "00";
            }

            auto round_time = static_cast<int64_t>(secs) * 500000LL;
            auto ms_val = round_time / 10000;
            int milliseconds = static_cast<int>((ms_val % 1000) / 10);

            char buffer[8];
            sprintf_s(buffer, "%02d", milliseconds);
            return std::string(buffer);
        }

        void reset_timer()
        {
            last_round_change = -1;
            change_count = 0;
            first_round = true;
            force_paused = false;
            seconds = 0;
            last_update = std::chrono::steady_clock::now();
            last_level_time = 0;
        }

        void update_round_timer()
        {
            const char* mapname = game::GetDvarString("mapname");
            bool is_frontend = utils::string::compare(mapname, "frontend");
            bool is_moon = utils::string::compare(mapname, "zombie_moon");
            bool is_doa = utils::string::compare(mapname, "zombietron");

            // moon can fuck it self
            if (is_frontend || is_moon || is_doa)
            {
                return;
            }

            // get level time
            int level_time = *game::G_LevelTime;

            // reset timer on level restart
            if (level_time < last_level_time)
            {
                reset_timer();
                last_level_time = level_time;
                return;
            }

            // set the last level time
            last_level_time = level_time;

            // increment seconds when not paused
            bool game_paused = *game::GamePaused == 4;
            bool pause_timer = game_paused || force_paused;
            auto now = std::chrono::steady_clock::now();

            // wait time is different on ascension
            int wait_time = *game::G_LevelId == 189 ? 390 : 237;

            if (pause_timer || level_time < wait_time)
            {
                // When paused, we want to reset our clock to "now" so that extra elapsed time is not accumulated.
                last_update = now;
            }
            else
            {
                // Compute the elapsed time since the last update.
                auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_update).count();

                // Only update if at least 50 ms have passed (the game timer conversion factor).
                if (elapsed_ms >= 50)
                {
                    int ticks = static_cast<int>(elapsed_ms / 50);
                    seconds += ticks;  // Increase our timer by the number of 50ms-ticks.
                    // Adjust the last_update time by the exact number of ticks counted.
                    last_update += std::chrono::milliseconds(ticks * 50);
                }
            }

            // Read the round change value.
            byte round_change = *game::RoundChange;
            int round = static_cast<int>(round_change);

            if (round != last_round_change)
            {
                last_round_change = round;

                // 255 indicates when the round number changes
                if (round == 255)
                {
                    change_count++;

                    if (change_count == 1)
                    {
                        // since we start the timer at first at a specific time, ignore the round 1 start
                        if (!first_round)
                        {
                            // reset seconds when a new round starts
                            seconds = 0;
                            Sleep(2300); // wait til the round number is visible.
                        }

                        force_paused = false;
                        last_update = std::chrono::steady_clock::now();
                    }
                    else if (change_count == 2)
                    {
                        // pause between rounds to show players their round time
                        force_paused = true;
                        first_round = false;
                        change_count = 0;
                    }
                }
            }

            Sleep(5);
        }

        void draw_round_timer()
        {
            if (game::GetDvarInt("cg_drawRoundTimer") == 0)
            {
                return;
            }

            game::dvar_t* dvar_x = game::GetDvar("cg_roundTimerX");
            game::dvar_t* dvar_y = game::GetDvar("cg_roundTimerY");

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
            std::string round_time = get_round_time();
            std::string round_ms = "." + get_round_ms();

            // calculate the width of each part
            int time_width = game::GetStringWidth(round_time.c_str(), std::numeric_limits<int>::max(), font);
            float ms_width = game::get_str_width(round_ms.c_str(), ms_scale);
            float total_width = time_width + ms_width;

            // update x based on the orientation dvar
            const char* orientation = game::GetDvarString("cg_roundTimerOrientation");
            float draw_x = base_x; // default left aligned
            if (utils::string::compare(orientation, "right"))
            {
                draw_x = base_x - (time_width + ms_width);
            }
            else if (utils::string::compare(orientation, "center"))
            {
                draw_x = base_x - (total_width / 2.0f);
            }

            // main round time
            game::R_AddCmdDrawText(
                round_time.c_str(),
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

            // round time milliseconds, slightly smaller
            float ms_draw_x = draw_x + time_width;
            game::R_AddCmdDrawText(
                round_ms.c_str(),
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
            scheduler::loop(draw_round_timer, scheduler::renderer);
            scheduler::loop(update_round_timer, scheduler::async);
        }
    };
}

REGISTER_COMPONENT(round_timer::component)