#pragma once

namespace dvars
{
	struct timer_dvars
	{
		game::dvar_s* draw = nullptr;
		game::dvar_s* draw_ms = nullptr;
		game::dvar_s* shadow = nullptr;
		game::dvar_s* font = nullptr;
		game::dvar_s* anchor = nullptr;
		game::dvar_s* scale = nullptr;
		game::dvar_s* pos_x = nullptr;
		game::dvar_s* pos_y = nullptr;
		game::dvar_s* color_r = nullptr;
		game::dvar_s* color_g = nullptr;
		game::dvar_s* color_b = nullptr;

		void register_all(const char* prefix, const char* desc_suffix, const int default_y);
	};

	extern timer_dvars game_timer;
	extern timer_dvars round_timer;
}