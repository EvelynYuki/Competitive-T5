#include <std_include.hpp>

#ifndef CT5_LITE
#include "trap_timers.hpp"

#include "renderer.hpp"
#include "threader.hpp"
#include "notify.hpp"

namespace trap_timers
{
	static settings::Toggle* draw_timers;
	static settings::Toggle* draw_millis;
	static settings::Toggle* draw_shadow;
	static settings::Choice* timers_font;
	static settings::Choice* timers_alignment;
	static settings::PreciseSlider* timers_scale;
	static settings::PreciseSlider* timers_x;
	static settings::PreciseSlider* timers_y;
	static settings::PreciseSlider* timer_spacing;
	static settings::Color* timers_color;
	static settings::Color* cooldown_color;

	static std::unordered_map<std::string, map_timings> map_timing_data;
	static std::vector<trap_timer> active_trap_timers;
	bool initialized = false;

	namespace
	{
		map_timings get_timings()
		{
			const auto mapname = game::get_map_name();

			auto it = map_timing_data.find(mapname);
			if (it != map_timing_data.end())
			{
				return it->second;
			}

			return { 0s, 0s };
		}

		void on_switch_activated()
		{
			// timings are map based with notifies
			const auto timings = get_timings();
			if (timings.active_time == 0s
				|| timings.cooldown_time == 0s)
			{
				return;
			}

			trap_timer t{};
			t.active_time = timings.active_time;
			t.cooldown_time = timings.cooldown_time;

			const auto total_time = t.active_time + t.cooldown_time;
			t.timer.set_countdown(true);
			t.timer.set_remaining(total_time);
			t.timer.start();

			active_trap_timers.emplace_back(std::move(t));
		}

		void on_lever_down()
		{
			if (game::get_map_name() != "zombie_cod5_sumpf")
			{
				return;
			}

			trap_timer t{};
			t.active_time = 30s;
			t.cooldown_time = 45s;

			const auto total_time = t.active_time + t.cooldown_time;
			t.timer.set_countdown(true);
			t.timer.set_remaining(total_time);
			t.timer.start();

			active_trap_timers.emplace_back(std::move(t));
		}

		void watch_for_pauses()
		{
			auto coop = game::is_coop();
			auto game_paused = game::is_paused();

			// don't pause timer in coop
			if (!coop)
			{
				for (auto it = active_trap_timers.begin(); it != active_trap_timers.end();)
				{
					auto& t = *it;
					const auto elasped = t.timer.elapsed();

					if (game_paused)
					{
						t.timer.pause();
					}
					else
					{
						t.timer.resume();
					}

					++it;
				}
			}
		}

		void update_trap_timers()
		{
			for (auto it = active_trap_timers.begin(); it != active_trap_timers.end();)
			{
				if (it->timer.remaining() <= 0ms)
				{
					it = active_trap_timers.erase(it);
					continue;
				}

				++it;
			}
		}

		void apply_alignment(float total_width, float& x)
		{
			const auto alignment = timers_alignment->get();
			if (std::strcmp(alignment, "Right") == 0)
			{
				x -= total_width;
			}
		}

		void draw_trap_timers()
		{
			if (!initialized)
			{
				return;
			}

			update_trap_timers();

			const auto draw = draw_timers->get();
			if (!draw)
			{
				return;
			}

			auto* font = settings::get_font(timers_font->get());
			if (!font)
			{
				return;
			}

			const auto x = timers_x->get();
			auto y = timers_y->get();

			const auto scale = timers_scale->get();
			const auto time_height = font->pixelHeight;

			const auto shadow = draw_shadow->get();
			const auto show_ms = draw_millis->get();

			for (const auto& t : active_trap_timers)
			{
				const auto c = timers_color->get();
				float color[4] = { c.r, c.g, c.b, c.a };
				const auto remaining = t.timer.remaining();

				// change when the traps are recharging
				if (remaining <= t.cooldown_time)
				{
					const auto cdc = cooldown_color->get();
					float final_cdc[4] = { cdc.r, cdc.g, cdc.b, cdc.a };
					std::memcpy(color, final_cdc, sizeof(color));
				}

				const auto time_str = t.timer.format(remaining, show_ms);
				const auto* time = time_str.c_str();

				const auto time_len = std::strlen(time);
				const auto time_width = game::R_TextWidth(time, time_len, font);

				auto time_x = x;
				apply_alignment(time_width * scale, time_x);

				game::rendering::text(
					time,
					font,
					time_x,
					y,
					scale,
					color,
					shadow
				);

				const auto spacing = timer_spacing->get();
				y += (time_height + spacing) * scale;
			}
		}
	}

	void register_settings()
	{
		static game::dvar_s* pl_drawTt =
			game::Dvar_RegisterBool("pl_drawTt", false, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ttMilliseconds =
			game::Dvar_RegisterBool("pl_ttMilliseconds", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ttShadow =
			game::Dvar_RegisterBool("pl_ttShadow", true, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ttFont =
			game::Dvar_RegisterString("pl_ttFont", "Normal", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ttAlignment =
			game::Dvar_RegisterString("pl_ttAlignment", "Left", game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ttScale =
			game::Dvar_RegisterFloat("pl_ttScale", 1.0f, 0.5f, 2.0f, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ttColor =
			game::Dvar_RegisterColor("pl_ttColor", 1.0f, 1.0f, 1.0f, 1.0f, game::DVAR_ARCHIVE, "");
		static game::dvar_s* pl_ttCooldownColor =
			game::Dvar_RegisterColor("pl_ttCooldownColor", 1.0f, 1.0f, 0.0f, 1.0f, game::DVAR_ARCHIVE, "");

		const auto x = static_cast<float>(*game::WindowWidth);
		static game::dvar_s* pl_ttX =
			game::Dvar_RegisterFloat("pl_ttX", 12.0f, 0.0f, x, game::DVAR_ARCHIVE, "");

		const auto y = static_cast<float>(*game::WindowHeight);
		static game::dvar_s* pl_ttY =
			game::Dvar_RegisterFloat("pl_ttY", 210.0f, 0.0f, y, game::DVAR_ARCHIVE, "");

		static game::dvar_s* pl_ttSpacing =
			game::Dvar_RegisterFloat("pl_ttSpacing", 0.0f, 0.0f, 10.0f, game::DVAR_ARCHIVE, "");

		// category
		static auto* category = new settings::Category("Trap Timers");
		settings::register_category(category);

		// toggle
		{
			draw_timers = new settings::Toggle("Enabled", "", "pl_drawTt");
			settings::register_setting(draw_timers, category);
		}

		// milliseconds
		{
			draw_millis = new settings::Toggle("Milliseconds", "", "pl_ttMilliseconds");
			settings::register_setting(draw_millis, category);
		}

		// shadow
		{
			draw_shadow = new settings::Toggle("Text Shadow", "", "pl_ttShadow");
			settings::register_setting(draw_shadow, category);
		}

		// font
		{
			timers_font = new settings::Choice(
				"Font", "",

				{
					"Debug (Large)",
					"Debug (Small)",
					"Console",
					"Extra Large",
					"Large",
					"Bold",
					"Normal",
					"Small"
				},

				"pl_ttFont"
			);
			settings::register_setting(timers_font, category);
		}

		// anchor
		{
			timers_alignment = new settings::Choice(
				"Alignment", "",

				{
					"Left",
					"Right"
				},

				"pl_ttAlignment"
			);
			settings::register_setting(timers_alignment, category);
		}

		// scale
		{
			timers_scale = new settings::PreciseSlider("Scale", "", "pl_ttScale", 0.1f, 0.5f);
			settings::register_setting(timers_scale, category);
		}

		// x
		{
			timers_x = new settings::PreciseSlider("X Position", "", "pl_ttX");
			settings::register_setting(timers_x, category);
		}

		// y
		{
			timers_y = new settings::PreciseSlider("Y Position", "", "pl_ttY");
			settings::register_setting(timers_y, category);
		}

		// spacing
		{
			timer_spacing = new settings::PreciseSlider("Spacing", "", "pl_ttSpacing");
			settings::register_setting(timer_spacing, category);
		}

		// color
		{
			timers_color = new settings::Color("Active Color", "", "pl_ttColor");
			settings::register_setting(timers_color, category);
		}

		// cooldown color
		{
			cooldown_color = new settings::Color("Cooldown Color", "", "pl_ttCooldownColor");
			settings::register_setting(cooldown_color, category);
		}

		initialized = true;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			map_timing_data =
			{
				{
					"zombie_theater",
					{ 40s, 60s }
				},
				{
					"zombie_pentagon",
					{ 40s, 60s }
				},
				{
					"zombie_cosmodrome",
					{ 40s, 60s }
				},
				{
					"zombie_cod5_asylum",
					{ 25s, 25s }
				},
				{
					"zombie_cod5_sumpf",
					{ 25s, 90s }
				},
				{
					"zombie_cod5_factory",
					{ 25s, 25s }
				},
			};

			renderer::add(draw_trap_timers);
			threader::add(watch_for_pauses);

			notify::on("switch_activated", on_switch_activated);
			notify::on("leverDown", on_lever_down);
		}

		void on_game_init() override
		{
			active_trap_timers.clear();
		}

		void on_game_shutdown() override
		{
			active_trap_timers.clear();
		}
	};
}

REGISTER_COMPONENT(trap_timers::component)
#endif
