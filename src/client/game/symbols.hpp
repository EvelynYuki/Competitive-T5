#pragma once

#define WEAK __declspec(selectany)

namespace game
{
	// Com
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Printf{ 0x43BF30 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintWarning{ 0x51CE50 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintError{ 0x5DFC40 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Error{ 0x651D90 };
	WEAK symbol<void __cdecl(int, const char*, int)> PrintToConsole{ 0x43c520 };
	WEAK symbol<void __cdecl(const char*)> Com_ShowError{ 0x4C9B60 };
	WEAK symbol<int> Com_FrameTime{ 0x2481764 };

	// Sounds
	WEAK symbol<void __cdecl(const snd_alias_t* alias, const char* filename, int size)> SND_AliasGetFileName{ 0x5050A0 };

	// Console
	WEAK symbol<field_t> g_consoleField{ 0xC72280 };
	WEAK symbol<void __cdecl(field_t*)> Field_Clear{ 0x50DB60 };
	WEAK symbol<void __cdecl(void)> Con_CancelAutoComplete{ 0x51B6B0 };

	WEAK symbol<int(int, int, const char*, ...)> SV_FormatGameCommand{ 0x6106E0 };

	// Commands
	WEAK symbol<void __cdecl(const char*, void (*)(void), cmd_function_s*)> Cmd_AddCommand{ 0x661400 };
	WEAK symbol<void(const char* cmdName)> Cmd_RemoveCommand{ 0x5F1A90 };
	WEAK symbol<int __cdecl(const char* cmdName)> Cmd_CommandExists{ 0x479DD0 };

	// Command buffer
	WEAK symbol<void __cdecl(int)> Cbuf_Lock{ 0x5fea60 };
	WEAK symbol<void __cdecl(int)> Cbuf_Unlock{ 0x56d400 };
	WEAK symbol<void __cdecl(int client_num, const char* text)> Cbuf_AddText{ 0x49B930 };
	WEAK symbol<void __cdecl(int client_num, const char* text)> Cbuf_InsertText{ 0x5B3EB0 };
	WEAK symbol<void __cdecl(int client_num, int controllerIndex)> Cbuf_Execute{ 0x639930 };
	WEAK symbol<void __cdecl(int client_num, int controllerIndex, const char* buffer)> Cbuf_ExecuteBuffer{ 0x480A00 };

	WEAK symbol<void* __cdecl(int)> Sys_GetValue{ 0x67D4F0 };
	WEAK symbol<void __cdecl()> Sys_ShowConsole{ 0x586100 };

	// Dvar value getters
	WEAK symbol<unsigned int __cdecl(const char*)> GetDvarInt{ 0x636670 };
	WEAK symbol<const char* __cdecl(const char*)> GetDvarString{ 0x57FF80 };
	WEAK symbol<bool __cdecl(const char*)> GetDvarBool{ 0x68B030 };
	WEAK symbol<double __cdecl(const char*)> GetDvarFloat{ 0x561EB0 };

	// Dvar value setters
	WEAK symbol<void __cdecl(const char*, int)> SetDvarInt{ 0x500100 };
	WEAK symbol<void __cdecl(const char*, const char*)> SetDvarString{ 0x666F30 };
	WEAK symbol<void __cdecl(dvar_s*, bool)> SetDvarBool{ 0x4B0C10 };
	WEAK symbol<void __cdecl(dvar_s*, float)> SetDvarFloat{ 0x61F7A9 };
	WEAK symbol<void __cdecl(const char*, float)> SetDvarFloatByName{ 0x441470 };
	WEAK symbol<void __cdecl(bool)> SetDvarInAutoExec{ 0x53D190 };

	WEAK symbol<dvar_s* __cdecl(const char*,
		const char* dvar_name,
		DvarSetSource source,
		unsigned int flags
	)> SetDvarFromStringByNameFromSource{ 0x426820 };

	// Dvar registering
	WEAK symbol<dvar_s* __cdecl(const char* dvarName,
		const char* value,
		unsigned __int16 flags,
		const char* description
	)> RegisterDvarString{ 0x59B3B0 };

	WEAK symbol<dvar_s* __cdecl(const char* dvarName,
		int value,
		int min,
		int max,
		unsigned __int16 flags,
		const char* description
	)> RegisterDvarInt{ 0x651910 };

	WEAK symbol<dvar_s* __cdecl(const char* dvarName,
		float value,
		float min,
		float max,
		unsigned __int16 flags,
		const char* description
	)> RegisterDvarFloat{ 0x679020 };

	WEAK symbol<dvar_s* __cdecl(const char* dvarName,
		bool value,
		unsigned __int16 flags,
		const char* description
	)> RegisterDvarBool{ 0x45BB20 };

	WEAK symbol<dvar_s* __cdecl(const char* dvarName,
		const char** valueList,
		int defaultIndex,
		unsigned int flags,
		const char* description
	)> RegisterDvarEnum{ 0x51BD00 };

	// Dvar finder
	WEAK symbol<dvar_s* __cdecl(const char* dvarName)> GetDvar{ 0x5AE810 };

	// Player
	WEAK symbol<int> WhitePlayerWeaponSlot1{ 0x01C08EFC };
	WEAK symbol<int> WhitePlayerWeaponSlot2{ 0x01C08F04 };
	WEAK symbol<int> WhitePlayerWeaponSlot3{ 0x01C08F0C };
	WEAK symbol<int> WhitePlayerWeaponSlot4{ 0x01C08F14 };
	WEAK symbol<int> WhitePlayerWeaponSlot5{ 0x01C08F1C };
	WEAK symbol<int> WhitePlayerWeaponSlot6{ 0x01C08F24 };
	WEAK symbol<int> WhitePlayerWeaponSlot7{ 0x01C08F2C };
	WEAK symbol<int> WhitePlayerWeaponSlot8{ 0x01C08F34 };
	WEAK symbol<int> WhitePlayerWeaponSlot9{ 0x01C08F3C };

	WEAK symbol<int> BluePlayerWeaponSlot1{ 0x01C0AC24 };
	WEAK symbol<int> BluePlayerWeaponSlot2{ 0x01C0AC2C };
	WEAK symbol<int> BluePlayerWeaponSlot3{ 0x01C0AC34 };
	WEAK symbol<int> BluePlayerWeaponSlot4{ 0x01C0AC3C };
	WEAK symbol<int> BluePlayerWeaponSlot5{ 0x01C0AC44 };
	WEAK symbol<int> BluePlayerWeaponSlot6{ 0x01C0AC4C };
	WEAK symbol<int> BluePlayerWeaponSlot7{ 0x01C0AC54 };
	WEAK symbol<int> BluePlayerWeaponSlot8{ 0x01C0AC5C };
	WEAK symbol<int> BluePlayerWeaponSlot9{ 0x01C0AC64 };

	WEAK symbol<int> YellowPlayerWeaponSlot1{ 0x01C0C94C };
	WEAK symbol<int> YellowPlayerWeaponSlot2{ 0x01C0C954 };
	WEAK symbol<int> YellowPlayerWeaponSlot3{ 0x01C0C95C };
	WEAK symbol<int> YellowPlayerWeaponSlot4{ 0x01C0C964 };
	WEAK symbol<int> YellowPlayerWeaponSlot5{ 0x01C0C96C };
	WEAK symbol<int> YellowPlayerWeaponSlot6{ 0x01C0C974 };
	WEAK symbol<int> YellowPlayerWeaponSlot7{ 0x01C0C97C };
	WEAK symbol<int> YellowPlayerWeaponSlot8{ 0x01C0C984 };
	WEAK symbol<int> YellowPlayerWeaponSlot9{ 0x01C0C98C };

	WEAK symbol<int> GreenPlayerWeaponSlot1{ 0x01C0E674 };
	WEAK symbol<int> GreenPlayerWeaponSlot2{ 0x01C0E67C };
	WEAK symbol<int> GreenPlayerWeaponSlot3{ 0x01C0E684 };
	WEAK symbol<int> GreenPlayerWeaponSlot4{ 0x01C0E68C };
	WEAK symbol<int> GreenPlayerWeaponSlot5{ 0x01C0E694 };
	WEAK symbol<int> GreenPlayerWeaponSlot6{ 0x01C0E69C };
	WEAK symbol<int> GreenPlayerWeaponSlot7{ 0x01C0E6A4 };
	WEAK symbol<int> GreenPlayerWeaponSlot8{ 0x01C0E6AC };
	WEAK symbol<int> GreenPlayerWeaponSlot9{ 0x01C0E6B4 };

	// Server
	WEAK symbol<int> G_LevelId{ 0x2F67B6C };
	WEAK symbol<int> G_LevelTime{ 0x1A79870 };
	WEAK symbol<int> G_EntitiesAllocated{ 0x1C0314C };
	WEAK symbol<int> Num_SnapshotEntities{ 0x286D034 };
	WEAK symbol<int> G_CurrentEntities{ 0x29A5608 };
	WEAK symbol<const char*> G_LanguageName{ 0x276C0D0 };

	WEAK symbol<int> GamePaused{ 0xc902b4 };
	WEAK symbol<byte> RoundChange{ 0x1a5695d };

	// Font Registering
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont_FastFile{ 0x6D30B0 };
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont_LoadObj{ 0x6D3010 };

	// Text Drawing
	WEAK symbol<void __cdecl(
		const char* text,
		int maxChars,
		Font_s* font,
		float x,
		float y,
		float xScale,
		float yScale,
		float rotation,
		const float* color,
		int style
	)> R_AddCmdDrawText{ 0x6D6460 };

	// debug drawing
	WEAK symbol<float __cdecl(
		int localClientNum,
		const ScreenPlacement* scrPlace,
		float y,
		meminfo_t* meminfo
	)> CG_DrawFPS{ 0x6779D0 };

	WEAK symbol<int __cdecl(
		struct ScreenPlacement* scrPlace,
		float x,
		float y,
		float xScale,
		float yScale,
		const char* s,
		const float* color,
		int align,
		Font_s* font
	)> CG_DrawDevString{ 0x589F90 };

	WEAK symbol<int __cdecl(
		const char* text,
		int maxChars,
		Font_s* font
	)> R_TextWidth{ 0x6D3110 };

	// Game Window
	WEAK symbol<int> WindowWidth{ 0x39660E0 }; // alternatives: 0x3966148 or 0x3966150
	WEAK symbol<int> WindowHeight{ 0x39660E4 }; // alternatives: 0x3966154 or 0x396614C

} // game