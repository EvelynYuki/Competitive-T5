#pragma once

#include <utils/timer.hpp>

namespace trap_timers
{
	struct active_trap_timer_t
	{
		std::string name;

		std::chrono::milliseconds active_time;
		std::chrono::milliseconds cooldown_time;

		bool cooldown_started = false;
		utils::timer::Timer timer;
	};

	struct trap_timer_t
	{
		game::vec3_t org;
		std::string sound_alias;
		std::string name;

		std::chrono::milliseconds active_time;
		std::chrono::milliseconds cooldown_time;
	};

	void register_settings();
}
