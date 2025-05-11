#pragma once

#define WEAK __declspec(selectany)

namespace game
{
	// Com
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Printf{ 0x43BF30 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintWarning{ 0x51CE50 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintError{ 0x5DFC40 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Error{ 0x651D90 };

	// Dvar
	WEAK symbol<unsigned int __cdecl(const char*)> Dvar_GetInt{ 0x636670 };
	WEAK symbol<const char* __cdecl(const char*)> Dvar_GetString{ 0x57FF80 };
	WEAK symbol<bool __cdecl(const char*)> Dvar_GetBool{ 0x68B030 };
	WEAK symbol<double __cdecl(const char*)> Dvar_GetDouble{ 0x561EB0 };

	WEAK symbol<void __cdecl(const char*, int)> Dvar_SetInt{ 0x500100 };
	WEAK symbol<void __cdecl(const char*, const char*)> Dvar_SetString{ 0x666F30 };
	WEAK symbol<void __cdecl(const char*, bool)> Dvar_SetBool{ 0x61F7A9 };
	WEAK symbol<void __cdecl(const char*, float)> Dvar_SetFloat{ 0x4B0C10 };

	// Player
	WEAK symbol<int> Client0_States{ 0x01A79868 };
	WEAK symbol<int> Client1_States{ 0x01A79BB4 };
	WEAK symbol<int> Client2_States{ 0x01A79F00 };
	WEAK symbol<int> Client3_States{ 0x01A7A24C };

	// Server
	WEAK symbol<int> CurrentMapId{ 0x02F67B6C };
	WEAK symbol<int> ElaspedServerTicks{ 0x01A79870 };
	WEAK symbol<const char*> CurrentLanguage{ 0x0276C0D0 };

	// Cbuf
	WEAK symbol<void __cdecl(int client_num, const char* text)> Cbuf_AddText{ 0x49B930 };

	// debug ScreenPlacement
	WEAK symbol<struct ScreenPlacement*> ScrPlaceView{ 0xC78DA0 };

	// Font Registering
	WEAK symbol<struct Font_s* __cdecl(const char*, int)> R_RegisterFont_FastFile{ 0x6D30B0 };
	WEAK symbol<struct Font_s* __cdecl(const char*, int)> R_RegisterFont_LoadObj{ 0x6D3010 };

	// Text Drawing
	WEAK symbol<int __cdecl(
		struct ScreenPlacement* scrPlace,
		float x,
		float y,
		float xScale,
		float yScale,
		const char* s,
		const float* color,
		int align,
		struct Font_s* font
	)> CG_DrawDevString{ 0x589F90 };

	WEAK symbol<void __cdecl(
		const char* text,
		int maxChars,
		struct Font_s* font,
		float x,
		float y,
		float xScale,
		float yScale,
		float rotation,
		const float* color,
		int style
	)> R_AddCmdDrawText{ 0x6D6460 };

} // game