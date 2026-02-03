#include <std_include.hpp>

#include "trap_timers.hpp"

#include "renderer.hpp"
#include "sound_monitor.hpp"
#include "game/rendering.hpp"

namespace trap_timers
{
	// important notes:
	// - trap timers will be a vertical list visually
	// - the timer name will be next to or above the timer, and the name is a toggle
	// - each trap piece has multiple unique origins that start sounds play from, so just choose one of them

	// trap timer flow:
	// 1. player pulls a trap, depending on the map these will vary, this starts a countdown timer
	//	  the time will be the time that the trap is on for, plus the cooldown of the trap
	// 2. once the trap cuts off, the timer color changes to the user selected color for cooldowns
	// 3. once the timer is done, remove the timer

	bool initalized = false;
	static std::vector<trap_timer_t> known_trap_data;
	static std::vector<active_trap_timer_t> active_trap_timers;

	static std::vector<game::vec3_t> pending_traps;
	static bool trap_scheduled = false;

	namespace
	{
		bool timer_exists(const std::string& name)
		{
			return std::ranges::any_of(active_trap_timers, [&](const auto& timer)
			{
				return timer.name == name;
			});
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

		void start_timer(trap_timer_t trap)
		{
			if (timer_exists(trap.name))
			{
				return;
			}

			active_trap_timer_t t{};
			t.name = trap.name;
			t.active_time = trap.active_time;
			t.cooldown_time = trap.cooldown_time;

			const auto total_time = trap.active_time + trap.cooldown_time;
			t.timer.set_countdown(true);
			t.timer.set_remaining(total_time);
			t.timer.start();

			active_trap_timers.emplace_back(std::move(t));

#ifdef CT5_DEBUG
			plugin::pluto()->logging()->warn(
				std::format("Started trap timer: {}", trap.name)
			);
#endif
		}

		void process_pending_traps()
		{
			for (const auto& pending : pending_traps)
			{
				for (const auto& trap : known_trap_data)
				{
					// the location needs to match exactly for the trap names
					if (game::org_cmp(pending, trap.org))
					{
						start_timer(trap);
					}
				}
			}

			// clear these, people will be hitting traps hundreds of times
			pending_traps.clear();
			trap_scheduled = false;
		}

		bool process_trap_start(game::SndStartAliasInfo* info)
		{
			// the origin being actually processed
			const auto p_org = game::vec3_t{
				info->org[0],
				info->org[1],
				info->org[2]
			};
			pending_traps.emplace_back(p_org);

			// i would like to not have duplicates
			if (!trap_scheduled)
			{
				trap_scheduled = true;
				plugin::pluto()->scheduler()->once(&process_pending_traps, scheduler::thread::game);
			}

			return false;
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

		void draw_trap_timers()
		{
			update_trap_timers();

			// attempt to get the font
			auto* font = settings::get_font("Large");
			if (!font)
			{
				return;
			}

			const float x = 40.0f;
			float y = 200.0f;

			const float scale = 1.0f;
			const float label_height = font->pixelHeight * scale;
			const float time_height = font->pixelHeight * scale;

			const float label_time_gap = 6.0f * scale;
			const float timer_padding = 12.0f * scale;

			const auto shadow = true;
			const auto show_ms = true;

			for (const auto& t : active_trap_timers)
			{
				// yellow while recharging
				float color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
				const auto remaining = t.timer.remaining();

				// yellow when active portion is done
				if (remaining <= t.cooldown_time)
				{
					color[2] = 0.f;
				}

				const auto* name = t.name.c_str();
				const auto time_str = t.timer.format(t.timer.remaining(), show_ms);
				const auto* time = time_str.c_str();

				// name
				game::rendering::text(
					name,
					font,
					x,
					y,
					scale,
					color,
					shadow
				);

				// time
				const float time_y = y + label_height + label_time_gap;
				game::rendering::text(
					time,
					font,
					x,
					time_y,
					scale,
					color,
					shadow
				);

				y += label_height + label_time_gap + time_height + timer_padding;
			}
		}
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

				// verruckt
				{ { 380, 491, 226 },	"zmb_elec_start",		"Bar Trap",			25s, 25s },
				{ { 856, -343, 226 },	"zmb_elec_start",		"DT Trap",			25s, 25s },

				// snn
				{ { 11266, 3332, -656 },	"zmb_elec_start",		"Doctors Quarters Trap",	25s, 25s },
				{ { 12238, -1024, -640 },	"zmb_elec_start",		"Storage Trap",				25s, 25s },
				{ { 8007, -1053, -688 },	"zmb_elec_start",		"Comm Room Trap",			25s, 25s },
				{ { 8254, 3054, -664 },		"zmb_elec_start",		"Fishing Hut Trap",			25s, 25s },
				{ { 9560, 1360, -576 },		"motor_start_right",	"Flogger",					30s, 45s },

				// der riese
				{ { -853, -376, 67 },	"zmb_elec_start",		"Thompson Trap",	25s, 25s },
				{ { 378, -1251, 62 },	"zmb_elec_start",		"Power Trap",		25s, 25s },
				{ { 728, 324, 65 },		"zmb_elec_start",		"Trench Trap",		25s, 25s },
			};

			renderer::add(draw_trap_timers);
			renderer::add(watch_for_pauses);

			// actually process these when played
			sound_monitor::listen("zmb_firetrap_start", process_trap_start);
			sound_monitor::listen("zmb_elec_start",		process_trap_start);
			sound_monitor::listen("motor_start_right",	process_trap_start);
		}

		void on_game_init() override
		{
			active_trap_timers.clear();
			pending_traps.clear();
			trap_scheduled = false;
		}

		void on_game_shutdown() override
		{
			active_trap_timers.clear();
			pending_traps.clear();
			trap_scheduled = false;
		}
	};
}

REGISTER_COMPONENT(trap_timers::component)
