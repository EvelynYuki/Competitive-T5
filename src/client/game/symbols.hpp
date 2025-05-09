#pragma once

#define WEAK __declspec(selectany)

namespace game
{
	// Com
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Printf{ 0x43BF30 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintWarning{ 0x51CE50 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintError{ 0x5DFC40 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Error{ 0x651D90 };
} // game