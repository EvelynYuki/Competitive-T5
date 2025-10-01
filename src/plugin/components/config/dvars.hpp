#pragma once

namespace dvars
{
	template <typename T>
	struct dvar_def
	{
		game::dvar_s** out;
		const char* name;
		T value;

		// optional because bool and string dont need this
		std::optional<T> min;
		std::optional<T> max;

		const char* description;
	};

	enum FontType
	{

	};

	enum AnchorType
	{
		LEFT = 0,
		CENTER = 1,
		RIGHT = 2
	};

	extern std::vector<game::dvar_s*> config_dvars;

	// game timer
	extern game::dvar_s* cg_drawGameTimer;
	extern game::dvar_s* cg_drawGameTimerMS;
	extern game::dvar_s* cg_gameTimerShadow;
	extern game::dvar_s* cg_gameTimerFont;
	extern game::dvar_s* cg_gameTimerAnchor;
	extern game::dvar_s* cg_gameTimerScale;
	extern game::dvar_s* cg_gameTimerX;
	extern game::dvar_s* cg_gameTimerY;
	extern game::dvar_s* cg_gameTimerColorR;
	extern game::dvar_s* cg_gameTimerColorG;
	extern game::dvar_s* cg_gameTimerColorB;

	// round timer
	extern game::dvar_s* cg_drawRoundTimer;
	extern game::dvar_s* cg_drawRoundTimerMS;
	extern game::dvar_s* cg_roundTimerShadow;
	extern game::dvar_s* cg_pauseRoundTimer;
	extern game::dvar_s* cg_roundTimerFont;
	extern game::dvar_s* cg_roundTimerAnchor;
	extern game::dvar_s* cg_roundTimerScale;
	extern game::dvar_s* cg_roundTimerX;
	extern game::dvar_s* cg_roundTimerY;
	extern game::dvar_s* cg_roundTimerColorR;
	extern game::dvar_s* cg_roundTimerColorG;
	extern game::dvar_s* cg_roundTimerColorB;
	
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
	extern game::dvar_s* cg_enableKnifeLunge;
	extern game::dvar_s* cg_alwaysFirstCharacter;
	extern game::dvar_s* cg_enableMuleKick;
	extern game::dvar_s* cg_drawMenuBlur;

	extern game::dvar_s* cg_muteCharacters;
	extern game::dvar_s* cg_muteZombies;
	extern game::dvar_s* cg_muteExcavatorAlarms;
}