#pragma once

#define WEAK __declspec(selectany)

namespace game
{
	template <typename T> struct base_symbol
	{
		base_symbol(const std::size_t address) : address_(address) {}

		[[nodiscard]] T* get() const { return reinterpret_cast<T*>(this->address_); }

		operator T* () const { return this->get(); }

		T* operator->() const { return this->get(); }

	private:
		std::size_t address_{};
	};

	template <typename T> struct symbol : base_symbol<T>
	{
		using base_symbol<T>::base_symbol;
	};

	template <typename T, typename... Args>
	struct symbol<T(Args...)> : base_symbol<T(Args...)>
	{
		using func_type = T(Args...);
		using base_symbol<func_type>::base_symbol;

		T operator()(Args... args) const
		{
			return ((T(*)(Args...))(this->get()))(args...);
		}
	};

#pragma region dvar_definitions

#define DVAR_DEF(name, addr) \
	static dvar_s*& name = *(dvar_s**)addr;

	// player_*
	DVAR_DEF(player_backSpeedScale, 0xBCD0DC);
	DVAR_DEF(player_strafeSpeedScale, 0xBCD1BC);

	// com_*
	DVAR_DEF(com_maxfps, 0x2481760);

	// cg_*
	DVAR_DEF(cg_drawFPS, 0x2F67B68);
	DVAR_DEF(cg_drawFPSLabels, 0x2FF6840);
	DVAR_DEF(cg_drawpaused, 0x2FF6844);
	DVAR_DEF(cg_debugInfoCornerOffset, 0x2FF6850);
	DVAR_DEF(cg_fov, 0x2FF6888);
	DVAR_DEF(cg_fovScale, 0x2FF66A8);
	DVAR_DEF(cg_fov_default, 0x2FF669C);

	DVAR_DEF(cg_ScoresColor_Zombie, 0x2FF82E0);
	DVAR_DEF(cg_ScoresColor_Gamertag_0, 0x2FF82E8);
	DVAR_DEF(cg_ScoresColor_Gamertag_1, 0x2FF82D0);
	DVAR_DEF(cg_ScoresColor_Gamertag_2, 0x2FF82F8);
	DVAR_DEF(cg_ScoresColor_Gamertag_3, 0x2FF8298);

	// lowAmmo*
	DVAR_DEF(lowAmmoWarningColor1, 0xBE3B84);
	DVAR_DEF(lowAmmoWarningColor2, 0xBE3B80);

	DVAR_DEF(lowAmmoWarningNoReloadColor1, 0xBE3B70);
	DVAR_DEF(lowAmmoWarningNoReloadColor2, 0xBE3B68);

	DVAR_DEF(lowAmmoWarningNoAmmoColor1, 0xBE3B60);
	DVAR_DEF(lowAmmoWarningNoAmmoColor2, 0xBE3B6C);

	// zombie*
	DVAR_DEF(zombietron, 0x247FDE8);
	DVAR_DEF(zombiemode, 0x243FDD4);

	// aim_*
	DVAR_DEF(aim_automelee_enabled, 0xBA62F0);

#pragma endregion

#pragma region font_definitions

#define FONT_DEF(name, addr) \
	static Font_s*& name = *(Font_s**)addr;

	FONT_DEF(smallDevFont, 0x2FF55F8);
	FONT_DEF(bigDevFont, 0x2FF55FC);
	FONT_DEF(consoleFont, 0x257613C);
	FONT_DEF(bigFont, 0x2576134);
	FONT_DEF(smallFont, 0x2576138);
	FONT_DEF(boldFont, 0x2576140);
	FONT_DEF(normalFont, 0x2576144);
	FONT_DEF(extraBigFont, 0x2576148);

#pragma endregion

	// Com
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Printf{ 0x43BF30 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintWarning{ 0x51CE50 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_PrintError{ 0x5DFC40 };
	WEAK symbol<void(int channel, const char* fmt, ...)> Com_Error{ 0x651D90 };
	WEAK symbol<void __cdecl(int, const char*, int)> PrintToConsole{ 0x43c520 };
	WEAK symbol<void __cdecl(const char*)> Com_ShowError{ 0x4C9B60 };
	WEAK symbol<int> Com_FrameTime{ 0x2481764 };
	WEAK symbol<int __cdecl(int clientNum)> Com_LocalClient_GetControllerIndex{ 0x4F3C70 };

	// Sys
	WEAK symbol<void* __cdecl(int)> Sys_GetValue{ 0x67D4F0 };
	WEAK symbol<void __cdecl()> Sys_ShowConsole{ 0x586100 };

	// VM
	WEAK symbol<void(
		game::scriptInstance_t inst,
		unsigned int notifyListOwnerId,
		unsigned int stringValue,
		game::VariableValue* top
	)> VM_Notify{ 0x8A87C0 };

	// Scr
	WEAK symbol<void __cdecl(
		scriptInstance_t inst,
		int clientNum,
		int entnum,
		int classnum,
		unsigned int stringValue,
		unsigned int paramcount
	)> Scr_NotifyNum_Internal{ 0x41D270 };

	WEAK symbol<void __cdecl(const char* value, scriptInstance_t inst)> Scr_AddString{ 0x5FD1F0 };
	WEAK symbol<void __cdecl(unsigned __int16* to, unsigned int from, scriptInstance_t inst)> Scr_SetString{ 0x406BD0 };
	WEAK symbol<const char* __cdecl(unsigned int index, scriptInstance_t inst)> Scr_GetString{ 0x567CB0 };

	// SL
	WEAK symbol<const char* __cdecl(int stringValue, scriptInstance_t scriptInstance)> SL_ConvertToString{ 0x687530 };
	WEAK symbol<unsigned int __cdecl(const char* str, unsigned int user, scriptInstance_t inst)> SL_GetString_{ 0x463130 };
	WEAK symbol<unsigned int __cdecl(const char* str, scriptInstance_t inst)> SL_FindString{ 0x42F420 };
	WEAK symbol<void __cdecl(const char* str, scriptInstance_t inst)> FreeString{ 0x4CA560 };
	WEAK symbol<char* __cdecl(const char* in, scriptInstance_t inst)> CopyString{ 0x542140 };

	// CL
	WEAK symbol<int(bool)> CL_PauseGame{ 0x62C2A0 };
	WEAK symbol<byte> CL_RoundChange{ 0x1A5695D };
	WEAK symbol<float> CL_XPos{ 0x1A79710 };

	// UI
	WEAK symbol<void __cdecl(int localClientNum, int state)> UI_Pause{ 0x4C2860 };

	// Sounds
	WEAK symbol<void __cdecl(const snd_alias_t* alias, const char* filename, int size)> SND_AliasGetFileName{ 0x5050A0 };
	WEAK symbol<int __cdecl(const char*)> SND_FindAliasID{ 0x653280 };
	WEAK symbol<int __cdecl(SndStartAliasInfo* startAliasInfo, unsigned int voice)> SD_StartAlias{ 0x5642B0 };
	WEAK symbol<void __cdecl()> SND_EndFrame{ 0x55C2E0 };

	// Commands
	WEAK symbol<void __cdecl(const char*, void (*)(void), cmd_function_s*)> Cmd_AddCommandInternal{ 0x661400 };
	WEAK symbol<void(const char* cmdName)> Cmd_RemoveCommand{ 0x5F1A90 };
	WEAK symbol<int __cdecl(const char* cmdName)> Cmd_CommandExists{ 0x479DD0 };
	WEAK symbol<int __cdecl()> Cmd_Argc{ 0x5E50C0 };
	WEAK symbol<const char* __cdecl(int index)> Cmd_Argv{ 0x557360 };

	// Command buffer
	WEAK symbol<void __cdecl(int)> Cbuf_Lock{ 0x5fea60 };
	WEAK symbol<void __cdecl(int)> Cbuf_Unlock{ 0x56d400 };
	WEAK symbol<void __cdecl(int client_num, const char* text)> Cbuf_AddText{ 0x49B930 };
	WEAK symbol<void __cdecl(int client_num, const char* text)> Cbuf_InsertText{ 0x5B3EB0 };
	WEAK symbol<void __cdecl(int client_num, int controllerIndex)> Cbuf_Execute{ 0x639930 };
	WEAK symbol<void __cdecl(int client_num, int controllerIndex, const char* buffer)> Cbuf_ExecuteBuffer{ 0x480A00 };

	// Dvars
	WEAK symbol<const char* __cdecl(const char*)> Dvar_GetString{ 0x57FF80 };
	WEAK symbol<int __cdecl(const char*)> Dvar_GetInt{ 0x636670 };
	WEAK symbol<bool __cdecl(const char*)> Dvar_GetBool{ 0x68B030 };
	WEAK symbol<float __cdecl(const char*)> Dvar_GetFloat{ 0x561EB0 };
	WEAK symbol<void __cdecl(const dvar_s*, float*)> Dvar_GetUnpackedColor{ 0x407310 };

	WEAK symbol<void __cdecl(const dvar_s*, const char*)> Dvar_SetString{ 0x44A2A0 };
	WEAK symbol<void __cdecl(const dvar_s*, int)> Dvar_SetInt{ 0x45A170 };
	WEAK symbol<void __cdecl(const dvar_s*, bool)> Dvar_SetBool{ 0x4B0C10 };
	WEAK symbol<void __cdecl(const dvar_s*, float)> Dvar_SetFloat{ 0x4FBD90 };
	WEAK symbol<void __cdecl(const dvar_s*, float, float)> Dvar_SetVec2{ 0x4B0F20 };
	WEAK symbol<void __cdecl(const dvar_s*, float, float, float, float)> Dvar_SetColor{ 0x5E27C0 };

	WEAK symbol<void __cdecl(const char*, const char*)> Dvar_SetStringByName{ 0x666F30 };
	WEAK symbol<void __cdecl(const char*, int)> Dvar_SetIntByName{ 0x500100 };
	WEAK symbol<void __cdecl(const char*, bool)> Dvar_SetBoolByName{ 0x454000 };
	WEAK symbol<void __cdecl(const char*, float)> Dvar_SetFloatByName{ 0x441470 };

	WEAK symbol<void __cdecl(bool)> SetDvarInAutoExec{ 0x53D190 };
	WEAK symbol<const char* __cdecl(dvar_s* dvar_)> Dvar_DisplayableValue{ 0x5B56F0 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvar_name,
		const char* string_value,
		DvarSetSource source,
		unsigned int flags
	)> Dvar_SetFromStringByNameFromSource{ 0x426820 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		dvarType_t type,
		unsigned __int16 flags,
		DvarValue value,
		DvarLimits domain,
		const char* description
	)> Dvar_RegisterVariant{ 0x862D70 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		float r,
		float g,
		float b,
		float a,
		unsigned __int16 flags,
		const char* description
	)> Dvar_RegisterColor{ 0x619AA0 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		const char* value,
		unsigned __int16 flags,
		const char* description
	)> Dvar_RegisterString{ 0x59B3B0 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		int value,
		int min,
		int max,
		unsigned __int16 flags,
		const char* description
	)> Dvar_RegisterInt{ 0x651910 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		float value,
		float min,
		float max,
		unsigned __int16 flags,
		const char* description
	)> Dvar_RegisterFloat{ 0x679020 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		bool value,
		unsigned __int16 flags,
		const char* description
	)> Dvar_RegisterBool{ 0x45BB20 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		const char** valueList,
		int defaultIndex,
		unsigned int flags,
		const char* description
	)> Dvar_RegisterEnum{ 0x51BD00 };

	WEAK symbol<dvar_s* __cdecl(const char* dvarName)> Dvar_FindVar{ 0x5AE810 };
	WEAK symbol<void __cdecl(const dvar_s* dvar_, unsigned int flags)> Dvar_AddFlags{ 0x43D730 };
	WEAK symbol<void __cdecl(dvar_s* dvar, DvarValue value, DvarSetSource source)> Dvar_SetVariant{ 0x861DE0 };

	// misc game values
	WEAK symbol<int> G_EntitiesAllocated{ 0x1C0314C };
	WEAK symbol<int> Num_SnapshotEntities{ 0x286D034 };
	WEAK symbol<int> G_CurrentEntities{ 0x29A5608 };
	WEAK symbol<int> cg_fakeEntitiesInuseCountFromMap{ 0x2F67B6C };
	WEAK symbol<int> G_LevelTime{ 0x1A79870 };
	WEAK symbol<const char*> G_LanguageName{ 0x276C0D0 };
	WEAK symbol<const char*> g_load{ 0xC7934C };
	WEAK symbol<scrVarPub_t[2]> gScrVarPub{ 0x32C8680 };

	// Font registering
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont_FastFile{ 0x6D30B0 };
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont_LoadObj{ 0x6D3010 };
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont{ 0x4DD5F0 };

	// Rendering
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

	WEAK symbol<float __cdecl(
		int localClientNum,
		const ScreenPlacement* scrPlace,
		float y,
		meminfo_t* meminfo
	)> CG_DrawFPS{ 0x6779D0 };

	// model
	WEAK symbol<int __cdecl(const char*)> G_ModelIndex{ 0x4294B0 };

	// Game Window
	WEAK symbol<int> WindowWidth{ 0x39660E0 };
	WEAK symbol<int> WindowHeight{ 0x39660E4 };
	WEAK symbol<const char*> G_WindowTitle{ 0x9D839C };

	WEAK symbol<void __cdecl(
		ScreenPlacement* scrPlace,
		int viewportX,
		int viewportY,
		int viewportWidth,
		int viewportHeight,
		float aspect
	)> ScrPlace_SetupViewport{ 0x44F440 };

	WEAK symbol<float> G_AspectRatio{ 0x2EE752C };
	WEAK symbol<int> RendererStarted{ 0x2B10C98 };

} // game
