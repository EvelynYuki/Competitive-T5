#pragma once

namespace components::game_timer
{
	struct round_time_t
	{
		int round;
		std::chrono::milliseconds accumulated;
	};

	std::vector<round_time_t>& get_times();
}
