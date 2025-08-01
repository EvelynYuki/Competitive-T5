#pragma once

namespace dvars
{
	struct timer_dvars
	{
		std::string name = "";

		game::dvar_s* draw = nullptr;
		game::dvar_s* draw_ms = nullptr;
		game::dvar_s* shadow = nullptr;
		game::dvar_s* font = nullptr;
		game::dvar_s* anchor = nullptr;
		game::dvar_s* scale = nullptr;
		game::dvar_s* x = nullptr;
		game::dvar_s* y = nullptr;
		game::dvar_s* color_r = nullptr;
		game::dvar_s* color_g = nullptr;
		game::dvar_s* color_b = nullptr;

		void register_all(const char* prefix, const char* desc_suffix, const float default_y);
	};

	extern timer_dvars game_timer;
	extern timer_dvars round_timer;
	extern game::dvar_s* cg_pauseRoundTimer;
	
	// misc features
	extern game::dvar_s* cg_reverseLabels;
	extern game::dvar_s* cg_drawBlackScreen;
	extern game::dvar_s* cg_drawReset;
	extern game::dvar_s* cg_drawBoxError;
	extern game::dvar_s* cg_drawDropsGrabbed;
	extern game::dvar_s* cg_drawGSpawn;
	extern game::dvar_s* cg_drawClaymores;
	extern game::dvar_s* cg_drawVelocity;

	extern game::dvar_s* cg_fixedBackspeed;
	extern game::dvar_s* cg_alwaysFirstCharacter;
	extern game::dvar_s* cg_enableMuleKick;
	extern game::dvar_s* cg_muteCharacters;
	extern game::dvar_s* cg_muteZombies;
	extern game::dvar_s* cg_muteExcavatorAlarms;
}