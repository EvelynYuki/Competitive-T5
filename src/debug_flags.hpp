#pragma once

// Debug flags for development builds. These should be disabled in release builds
// as some debug prints might contain information that a player might not know otherwise.
//
// To enable a flag, comment out the "#undef" line below it's define.
//
// - CT5_DEBUG is used for general debug printing
// - SOUND_DEBUG is used for debugging sounds in the game, such as the name and location

#define CT5_DEBUG
#undef CT5_DEBUG

#define SOUND_DEBUG
#undef SOUND_DEBUG
