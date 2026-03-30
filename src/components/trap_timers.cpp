#include <std_include.hpp>

#ifndef CT5_LITE

#include "trap_timers.hpp"

#include "renderer.hpp"
#include "threader.hpp"
#include "sound_monitor.hpp"

namespace trap_timers
{
	bool initalized = false;

	static settings::Toggle* draw_timers;
	static settings::Toggle* draw_millis;
	static settings::Toggle* draw_shadow;
	static settings::Choice* timers_font;
	static settings::Choice* timers_alignment;
	static settings::PreciseSlider* timers_scale;
	static settings::PreciseSlider* timers_x;
	static settings::PreciseSlider* timers_y;
	static settings::Color* timers_color;
	static settings::Color* cooldown_color;

	static std::vector<trap_timer> known_trap_data;
	static std::vector<active_trap_timer> active_trap_timers;

	namespace
	{
		bool is_timer_active(const std::string& name)
		{
			return std::ranges::any_of(active_trap_timers, [&](const auto& timer)
			{
				return timer.name == name;
			});
		}

		void start_timer(const trap_timer& trap)
		{
			if (is_timer_active(trap.name))
			{
#ifdef DEBUG
				plugin::get()->get_interface()->logging()->warn(
					std::format("Trap timer for '{}' is already active, skipping...", trap.name)
				);
#endif
				return;
			}

			active_trap_timer t{};
			t.name = trap.name;
			t.active_time = trap.active_time;
			t.cooldown_time = trap.cooldown_time;

			const auto total_time = trap.active_time + trap.cooldown_time;
			t.timer.set_countdown(true);
			t.timer.set_remaining(total_time);
			t.timer.start();

			active_trap_timers.emplace_back(std::move(t));

#ifdef DEBUG
			plugin::get()->get_interface()->logging()->warn(
				std::format("Started trap timer: {}", trap.name)
			);
#endif
		}

		void process_pending_trap(const game::vec3_t& pending)
		{
			for (const auto& trap : known_trap_data)
			{
#ifdef DEBUG
				const auto& trap_name = trap.name;
				const auto trap_origin = std::format("({}, {}, {})", trap.org.x, trap.org.y, trap.org.z);
				const auto pending_origin = std::format("({}, {}, {})", pending.x, pending.y, pending.z);
				plugin::get()->get_interface()->logging()->warn(
					std::format("Known trap '{}' is located at {}", trap_name, trap_origin)
				);
				plugin::get()->get_interface()->logging()->warn(
					std::format("Ours is located at {}", pending_origin)
				);
#endif

				// the location needs to match exactly for the trap names
				if (game::org_cmp(pending, trap.org))
				{
#ifdef DEBUG
					plugin::get()->get_interface()->logging()->warn(
						std::format("Processing trap sound alias for trap '{}', located at {}", trap_name, trap_origin)
					);
#endif
					start_timer(trap);
				}
			}
		}

		bool process_trap_start(game::SndStartAliasInfo* info)
		{
			const auto origin = game::vec3_t{
				info->org[0],
				info->org[1],
				info->org[2]
			};
			process_pending_trap(origin);

			return false;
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
			if (!initalized)
			{
				return;
			}

			update_trap_timers();

			const auto draw = draw_timers->get();
			if (!draw)
			{
				return;
			}

			// attempt to get the font
			auto* font = settings::get_font(timers_font->get());
			if (!font)
			{
				return;
			}

			const float x = timers_x->get();
			float y = timers_y->get();

			const float scale = timers_scale->get();
			const float label_height = font->pixelHeight * scale;
			const float time_height = font->pixelHeight * scale;

			const float label_time_gap = 6.0f * scale;
			const float timer_padding = 12.0f * scale;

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

				const auto* name = t.name.c_str();
				const auto time_str = t.timer.format(remaining, show_ms);
				const auto* time = time_str.c_str();

				// name
				{
					const auto name_len = std::strlen(name);
					const auto name_width = static_cast<float>(game::R_TextWidth(name, name_len, font));

					auto name_x = x;
					apply_alignment(name_width * scale, name_x);

					game::rendering::text(
						name,
						font,
						name_x,
						y,
						scale,
						color,
						shadow
					);
				}

				// time
				{
					const auto time_len = std::strlen(time);
					const auto time_width = static_cast<float>(game::R_TextWidth(time, time_len, font));

					auto time_x = x;
					const float time_y = y + label_height + label_time_gap;
					apply_alignment(time_width * scale, time_x);

					game::rendering::text(
						time,
						font,
						time_x,
						time_y,
						scale,
						color,
						shadow
					);
				}

				y += label_height + label_time_gap + time_height + timer_padding;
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

		// category
		static auto* category = new settings::Category("Trap Timers");
		settings::register_category(category);

		// disclaimer
		{
			static auto* info = new settings::Text(
				"Disclaimer: On certain maps this might not work correctly.",
				{
					1.0f,
					200.0f / 255.0f,
					55.0f / 255.0f,
					0.85f
				}
			);
			settings::register_setting(info, category);
		}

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

		initalized = true;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			known_trap_data =
			{
				// kino
				{ { -970, -577, 73 },	"zmb_firetrap_start",	"Fire Trap",		40s, 60s },
				{ { -63, -352, 46 },	"zmb_elec_start",		"Theater Trap",		40s, 60s },
				{ { 998, 1604, -9 },	"zmb_elec_start",		"Dressing Trap",	40s, 60s },
				{ { 964, -768, 327 },	"zmb_elec_start",		"Mule Trap",		40s, 60s },

				// five
				{ { -782, 3048, 24 },	"zmb_elec_start",		"QR Trap",			40s, 60s },
				{ { -628, 2122, 24 },	"zmb_elec_start",		"MPL Trap",			40s, 60s },

				// ascension
				{ { 147, 1904, -161 },	"zmb_firetrap_start",	"Mule Trap",		40s, 60s },
				{ { -185, -86, -133 },	"zmb_firetrap_start",	"Stam Trap",		40s, 60s },

				// verruckt
				{ { 380, 491, 226 },	"zmb_elec_start",		"Bar Trap",			25s, 25s },
				{ { 856, -343, 226 },	"zmb_elec_start",		"DT Trap",			25s, 25s },

				// snn
				{ { 11266, 3332, -656 },	"zmb_elec_start",		"Doctors Quarters Trap",	25s, 90s },
				{ { 12238, -1024, -640 },	"zmb_elec_start",		"Storage Trap",				25s, 90s },
				{ { 8007, -1053, -688 },	"zmb_elec_start",		"Comm Room Trap",			25s, 90s },
				{ { 8254, 3054, -664 },		"zmb_elec_start",		"Fishing Hut Trap",			25s, 90s },
				{ { 9560, 1360, -576 },		"motor_start_right",	"Flogger",					30s, 45s },

				// der riese
				{ { -853, -376, 67 },	"zmb_elec_start",		"Thompson Trap",	25s, 25s },
				{ { 378, -1251, 62 },	"zmb_elec_start",		"Power Trap",		25s, 25s },
				{ { 728, 324, 65 },		"zmb_elec_start",		"Trench Trap",		25s, 25s },
			};

			renderer::add(draw_trap_timers);
			threader::add(watch_for_pauses);

			// actually process these when played
			sound_monitor::listen("zmb_firetrap_start", process_trap_start);
			sound_monitor::listen("zmb_elec_start",		process_trap_start);
			sound_monitor::listen("motor_start_right",	process_trap_start);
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
