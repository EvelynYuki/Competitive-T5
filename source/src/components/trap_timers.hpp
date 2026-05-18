#pragma once

#include <utils/timer.hpp>

namespace components::trap_timers
{
	using timing = std::chrono::milliseconds;

	struct map_timings_t
	{
		timing active_time;
		timing cooldown_time;
	};

	struct trap_timer_t
	{
		timing active_time;
		timing cooldown_time;

		bool cooldown_started = false;
		utils::timer::Timer timer;
	};
}
