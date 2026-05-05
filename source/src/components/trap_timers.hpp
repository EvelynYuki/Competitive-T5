#pragma once

#ifndef CT5_LITE
#include <utils/timer.hpp>

namespace trap_timers
{
	using timing = std::chrono::milliseconds;

	struct map_timings
	{
		timing active_time;
		timing cooldown_time;
	};

	struct trap_timer
	{
		timing active_time;
		timing cooldown_time;

		bool cooldown_started = false;
		utils::timer::Timer timer;
	};

	void register_settings();
}
#endif
