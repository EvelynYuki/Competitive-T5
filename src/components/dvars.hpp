#pragma once

namespace dvars
{
	// general
	extern game::dvar_s* pl_drawWatermark;
	extern game::dvar_s* pl_alwaysFirstCharacter;
	extern game::dvar_s* pl_enablePauseBlur;

	// gameplay
	extern game::dvar_s* pl_fixedBackspeed;
	extern game::dvar_s* pl_enableKnifeLunge;
	extern game::dvar_s* pl_enableMuleKick;

	// sounds
	extern game::dvar_s* pl_muteCharacters;
	extern game::dvar_s* pl_muteZombies;
	extern game::dvar_s* pl_muteExcavatorAlarms;
}

#include "dvar_sync.hpp"
