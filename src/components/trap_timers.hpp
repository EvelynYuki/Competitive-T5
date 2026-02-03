#pragma once

namespace trap_timers
{
	struct trap_timer_t
	{
		game::vec3_t org;
		std::string sound_alias;
		std::string trap_name;
	};

	void register_settings();
}
