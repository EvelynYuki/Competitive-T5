#pragma once

namespace round_monitor
{
	extern int round_number;

	void track_special_round(int round_number);
	void clear_tracked_rounds();
	void draw_special_rounds();
}