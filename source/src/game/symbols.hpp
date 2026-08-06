#pragma once

#include <utils/symbol.hpp>

namespace game
{
	// dvars
	WEAK symbol<dvar_s> com_maxfps{ 0x2481760 };
	WEAK symbol<dvar_s> zombietron{ 0x247FDE8 };
	WEAK symbol<dvar_s> zombiemode{ 0x243FDD4 };
	WEAK symbol<dvar_s> aim_automelee_enabled{ 0xBA62F0 };

	WEAK symbol<dvar_s> player_backSpeedScale{ 0xBCD0DC };
	WEAK symbol<dvar_s> player_strafeSpeedScale{ 0xBCD1BC };

	WEAK symbol<dvar_s> cg_fov{ 0x2FF6888 };
	WEAK symbol<dvar_s> cg_drawFPS{ 0x2F67B68 };
	WEAK symbol<dvar_s> cg_debugAnimData{ 0x2F67C00 };
	WEAK symbol<dvar_s> cg_fovScale{ 0x2FF66A8 };
	WEAK symbol<dvar_s> cg_drawpaused{ 0x2FF6844 };
	WEAK symbol<dvar_s> cg_fov_default{ 0x2FF669C };
	WEAK symbol<dvar_s> cg_drawFPSLabels{ 0x2FF6840 };
	WEAK symbol<dvar_s> cg_debugInfoCornerOffset{ 0x2FF6850 };

	WEAK symbol<dvar_s> cg_ScoresColor_Zombie{ 0x2FF82E0 };
	WEAK symbol<dvar_s> cg_ScoresColor_Gamertag_0{ 0x2FF82E8 };
	WEAK symbol<dvar_s> cg_ScoresColor_Gamertag_1{ 0x2FF82D0 };
	WEAK symbol<dvar_s> cg_ScoresColor_Gamertag_2{ 0x2FF82F8 };
	WEAK symbol<dvar_s> cg_ScoresColor_Gamertag_3{ 0x2FF8298 };

	WEAK symbol<dvar_s> lowAmmoWarningColor1{ 0xBE3B84 };
	WEAK symbol<dvar_s> lowAmmoWarningColor2{ 0xBE3B80 };
	WEAK symbol<dvar_s> lowAmmoWarningNoAmmoColor1{ 0xBE3B60 };
	WEAK symbol<dvar_s> lowAmmoWarningNoAmmoColor2{ 0xBE3B6C };
	WEAK symbol<dvar_s> lowAmmoWarningNoReloadColor1{ 0xBE3B70 };
	WEAK symbol<dvar_s> lowAmmoWarningNoReloadColor2{ 0xBE3B68 };

	// misc
	WEAK symbol<HWND> hwnd{ 0x27706BC };
	WEAK symbol<char*> zombieDevNames{ 0xB77360 };
	WEAK symbol<int> G_LevelTime{ 0x1A79870 };
	WEAK symbol<int> G_CurrentEntities{ 0x29A5608 };
	WEAK symbol<int> G_EntitiesAllocated{ 0x1C0314C };
	WEAK symbol<int> Num_SnapshotEntities{ 0x286D034 };
	WEAK symbol<const char*> G_LanguageName{ 0x276C0D0 };

	WEAK symbol<int> WindowWidth{ 0x39660E0 };
	WEAK symbol<int> WindowHeight{ 0x39660E4 };
	WEAK symbol<const char*> G_WindowTitle{ 0x9D839C };

	WEAK symbol<IDirect3DDevice9*> dx_device{ 0x3963448 };
	WEAK symbol<vidConfig_t> vidConfig{ 0x3966148 };
	WEAK symbol<DxGlobals> dx{ 0x3963440 };
	WEAK symbol<float*> viewangles{ 0x2911E20 };

	// g
	WEAK symbol<float> G_AspectRatio{ 0x2EE752C };
	WEAK symbol<int __cdecl(const char*)> G_ModelIndex{ 0x4294B0 };

	// r
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont{ 0x4DD5F0 };
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont_LoadObj{ 0x6D3010 };
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont_FastFile{ 0x6D30B0 };
	WEAK symbol<int __cdecl(const char* text, int maxChars, Font_s* font)> R_TextWidth{ 0x6D3110 };
	WEAK symbol<void __cdecl(const char* text, int maxChars, Font_s* font, float x, float y, float xScale,
		float yScale, float rotation, const float* color, int style)> R_AddCmdDrawText{ 0x6D6460 };

	// cl
	WEAK symbol<float> CL_XPos{ 0x1A79710 };
	WEAK symbol<byte> CL_RoundChange{ 0x1A5695D };
	WEAK symbol<int(bool)> CL_PauseGame{ 0x62C2A0 };

	// cg
	WEAK symbol<int> cg_fakeEntitiesInuseCountFromMap{ 0x2F67B6C };
	WEAK symbol<float __cdecl(int localClientNum, const ScreenPlacement* scrPlace,
		float y, meminfo_t* meminfo)> CG_DrawFPS{ 0x6779D0 };
	WEAK symbol<float __cdecl(ScreenPlacement* scrPlace, float x, float y, float xScale, float yScale,
		const char* s, const float* color, int align, Font_s* font)> CG_DrawDevString{ 0x589F90 };
	WEAK symbol<float __cdecl(const ScreenPlacement* sP,
		float posX,
		float posY,
		float labelWidth,
		const char* text,
		const char* label,
		const float* color)> CG_CornerDebugPrint{ 0x772FE0 };

	// sl
	WEAK symbol<void __cdecl(const char* str,
		scriptInstance_t inst)> FreeString{ 0x4CA560 };
	WEAK symbol<char* __cdecl(const char* in,
		scriptInstance_t inst)> CopyString{ 0x542140 };
	WEAK symbol<unsigned int __cdecl(const char* str,
		scriptInstance_t inst)> SL_FindString{ 0x42F420 };
	WEAK symbol<const char* __cdecl(unsigned int stringValue,
		scriptInstance_t scriptInstance)> SL_ConvertToString{ 0x687530 };
	WEAK symbol<unsigned int __cdecl(const char* str, unsigned int user,
		scriptInstance_t inst)> SL_GetString_{ 0x463130 };

	// in
	WEAK symbol<void()> IN_Frame{ 0x58C520 };
	WEAK symbol<void(int)> IN_MouseEvent{ 0x5C24A0 };

	// ui
	WEAK symbol<void __cdecl(int localClientNum, int state)> UI_Pause{ 0x4C2860 };

	// vm
	WEAK symbol<void(scriptInstance_t inst, unsigned int notifyListOwnerId, unsigned int stringValue,
		VariableValue* top)> VM_Notify{ 0x8A87C0 };

	// com
	WEAK symbol<int> Com_FrameTime{ 0x2481764 };
	WEAK symbol<void()> Com_Frame_Try_Block_Function{ 0x82C850 };
	WEAK symbol<void __cdecl(const char*)> Com_ShowError{ 0x4C9B60 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Error{ 0x651D90 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Printf{ 0x43BF30 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintError{ 0x5DFC40 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintWarning{ 0x51CE50 };
	WEAK symbol<int __cdecl(int clientNum)> Com_LocalClient_GetControllerIndex{ 0x4F3C70 };

	// sys
	WEAK symbol<void __cdecl()> Sys_ShowConsole{ 0x586100 };
	WEAK symbol<void* __cdecl(int)> Sys_GetValue{ 0x67D4F0 };

	// snd
	WEAK symbol<void __cdecl()> SND_EndFrame{ 0x55C2E0 };
	WEAK symbol<int __cdecl(const char*)> SND_FindAliasID{ 0x653280 };
	WEAK symbol<int __cdecl(SndStartAliasInfo* startAliasInfo,
		unsigned int voice)> SD_StartAlias{ 0x5642B0 };
	WEAK symbol<void __cdecl(const snd_alias_t* alias, const char* filename,
		int size)> SND_AliasGetFileName{ 0x5050A0 };

	// cmd
	WEAK symbol<int __cdecl()> Cmd_Argc{ 0x5E50C0 };
	WEAK symbol<const char* __cdecl(int index)> Cmd_Argv{ 0x557360 };
	WEAK symbol<void(const char* cmdName)> Cmd_RemoveCommand{ 0x5F1A90 };
	WEAK symbol<int __cdecl(const char* cmdName)> Cmd_CommandExists{ 0x479DD0 };
	WEAK symbol<void __cdecl(const char*, void (*)(void),
		cmd_function_s*)> Cmd_AddCommandInternal{ 0x661400 };

	// scr
	WEAK symbol<void __cdecl(const char* value,
		scriptInstance_t inst)> Scr_AddString{ 0x5FD1F0 };
	WEAK symbol<const char* __cdecl(unsigned int index,
		scriptInstance_t inst)> Scr_GetString{ 0x567CB0 };
	WEAK symbol<void __cdecl(unsigned __int16* to, unsigned int from,
		scriptInstance_t inst)> Scr_SetString{ 0x406BD0 };
	WEAK symbol<void __cdecl(scriptInstance_t inst, int clientNum, int entnum, int classnum,
		unsigned int stringValue, unsigned int paramcount)> Scr_NotifyNum_Internal{ 0x41D270 };
	WEAK symbol<void __cdecl()> GScr_SetZombieName{ 0x8060E0 };
	WEAK symbol<scrVarGlob_t*> gScrVarGlob{ 0x32C8580 };
	WEAK symbol<scrVarPub_t*> gScrVarPub{ 0x32C8680 };

	// cbuf
	WEAK symbol<void __cdecl(int)> Cbuf_Lock{ 0x5FEA60 };
	WEAK symbol<void __cdecl(int)> Cbuf_Unlock{ 0x56D400 };
	WEAK symbol<void __cdecl(int client_num, const char* text)> Cbuf_AddText{ 0x49B930 };
	WEAK symbol<void __cdecl(int client_num, const char* text)> Cbuf_InsertText{ 0x5B3EB0 };
	WEAK symbol<void __cdecl(int client_num, int controllerIndex)> Cbuf_Execute{ 0x639930 };
	WEAK symbol<void __cdecl(int client_num, int controllerIndex,
		const char* buffer)> Cbuf_ExecuteBuffer{ 0x480A00 };

	// dvar
	WEAK symbol<int __cdecl(const char*)> Dvar_GetInt{ 0x636670 };
	WEAK symbol<bool __cdecl(const char*)> Dvar_GetBool{ 0x68B030 };
	WEAK symbol<float __cdecl(const char*)> Dvar_GetFloat{ 0x561EB0 };
	WEAK symbol<const char* __cdecl(const char*)> Dvar_GetString{ 0x57FF80 };
	WEAK symbol<void __cdecl(const dvar_s*, float*)> Dvar_GetUnpackedColor{ 0x407310 };

	WEAK symbol<void __cdecl(const dvar_s*, int)> Dvar_SetInt{ 0x45A170 };
	WEAK symbol<void __cdecl(const dvar_s*, bool)> Dvar_SetBool{ 0x4B0C10 };
	WEAK symbol<void __cdecl(const dvar_s*, float)> Dvar_SetFloat{ 0x4FBD90 };
	WEAK symbol<void __cdecl(const dvar_s*, float, float)> Dvar_SetVec2{ 0x4B0F20 };
	WEAK symbol<void __cdecl(const dvar_s*, const char*)> Dvar_SetString{ 0x44A2A0 };
	WEAK symbol<void __cdecl(const dvar_s*, float, float, float, float)> Dvar_SetColor{ 0x5E27C0 };

	WEAK symbol<void __cdecl(bool)> Dvar_SetInAutoExec{ 0x53D190 };
	WEAK symbol<void __cdecl(const char*, int)> Dvar_SetIntByName{ 0x500100 };
	WEAK symbol<void __cdecl(const char*, bool)> Dvar_SetBoolByName{ 0x454000 };
	WEAK symbol<void __cdecl(const char*, float)> Dvar_SetFloatByName{ 0x441470 };
	WEAK symbol<const char* __cdecl(dvar_s* dvar)> Dvar_DisplayableValue{ 0x5B56F0 };
	WEAK symbol<void __cdecl(const char*, const char*)> Dvar_SetStringByName{ 0x666F30 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName, const char* string, DvarSetSource source,
		unsigned int flags)> Dvar_SetFromStringByNameFromSource{ 0x426820 };

	WEAK symbol<void __cdecl(dvar_s*, DvarSetSource)> Dvar_Reset{ 0x51D1C0 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName)> Dvar_FindVar{ 0x5AE810 };
	WEAK symbol<void __cdecl(const dvar_s* dvar_, unsigned int flags)> Dvar_AddFlags{ 0x43D730 };
	WEAK symbol<void __cdecl(dvar_s* dvar, DvarValue value, DvarSetSource source)> Dvar_SetVariant{ 0x861DE0 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName, bool value, unsigned __int16 flags,
		const char* description)> Dvar_RegisterBool{ 0x45BB20 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName, const char* value, unsigned __int16 flags,
		const char* description)> Dvar_RegisterString{ 0x59B3B0 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName, int value, int min, int max, unsigned __int16 flags,
		const char* description)> Dvar_RegisterInt{ 0x651910 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName, float value, float min, float max, unsigned __int16 flags,
		const char* description)> Dvar_RegisterFloat{ 0x679020 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName, float r, float g, float b, float a, unsigned __int16 flags,
		const char* description)> Dvar_RegisterColor{ 0x619AA0 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName, const char** valueList, int defaultIndex, unsigned int flags,
		const char* description)> Dvar_RegisterEnum{ 0x51BD00 };
	WEAK symbol<dvar_s* __cdecl(const char* dvarName, dvarType_t type, unsigned __int16 flags, DvarValue value,
		DvarLimits domain, const char* description)> Dvar_RegisterVariant{ 0x862D70 };

	// scrplace
	WEAK symbol<void __cdecl(ScreenPlacement* scrPlace, int viewportX, int viewportY, int viewportWidth,
		int viewportHeight, float aspect)> ScrPlace_SetupViewport{ 0x44F440 };
}
