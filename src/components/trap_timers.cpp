#include <std_include.hpp>

#include "trap_timers.hpp"

#include "renderer.hpp"
#include "sound_monitor.hpp"
#include "game/rendering.hpp"

#include <utils/timer.hpp>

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

	// trap sounds:
	//	- zmb_firetrap_start
	//	- zmb_elec_start

	bool initalized = false;
	static std::vector<trap_timer_t> known_trap_data;
	static std::vector<utils::timer::Timer> active_trap_timers;

	static std::vector<game::vec3_t> pending_traps;
	static bool trap_scheduled = false;

	namespace
	{
		void start_timer(trap_timer_t trap)
		{
			plugin::pluto()->logging()->warn(std::format("Trap activated: {}", trap.trap_name));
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

		void draw_trap_timers()
		{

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
				{ { -970, -577, 73 },	"zmb_firetrap_start",	"Fire Trap" },
				{ { -63, -352, 46 },	"zmb_elec_start",		"Theater Trap" },
				{ { 998, 1604, -9 },	"zmb_elec_start",		"Dressing Trap" },
				{ { 964, -768, 327 },	"zmb_elec_start",		"Mule Trap" },

				// five
				{ { -782, 3048, 24 },	"zmb_elec_start",		"QR Trap" },
				{ { -628, 2122, 24 },	"zmb_elec_start",		"MPL Trap" },

				// ascension
				{ { 147, 1904, -161 },	"zmb_firetrap_start",	"Mule Trap" },

				// verruckt
				{ { 380, 491, 226 },	"zmb_elec_start",		"Bar Trap" },
				{ { 856, -343, 226 },	"zmb_elec_start",		"DT Trap" },

				// snn
				{ { 11266, 3332, -656 },	"zmb_elec_start",		"Doctors Quarters Trap" },
				{ { 12238, -1024, -640 },	"zmb_elec_start",		"Storage Trap" },
				{ { 8007, -1053, -688 },	"zmb_elec_start",		"Comm Room Trap" },
				{ { 8254, 3054, -664 },		"zmb_elec_start",		"Fishing Hut Trap" },
				{ { 9560, 1360, -576 },		"motor_start_right",	"Flogger" },

				// der riese
				{ { -853, -376, 67 },	"zmb_elec_start",		"Thompson Trap" },
				{ { 378, -1251, 62 },	"zmb_elec_start",		"Power Trap" },
				{ { 728, 324, 65 },		"zmb_elec_start",		"Trench Trap" },
			};

			renderer::add(draw_trap_timers);

			// actually process these when played
			sound_monitor::listen("zmb_firetrap_start", process_trap_start);
			sound_monitor::listen("zmb_elec_start", process_trap_start);
		}
	};
}

REGISTER_COMPONENT(trap_timers::component)
