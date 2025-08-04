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
		game::VariableValue value
	)> VM_Notify{ 0x8A87C0 };

	// SL
	WEAK symbol<const char*(
		int stringValue,
		int scriptInstance
	)> SL_ConvertToString{ 0x687530 };

	// CL
	WEAK symbol<int(bool)> CL_PauseGame{ 0x62C2A0 };

	// UI
	WEAK symbol<void __cdecl(int localClientNum, int state)> UI_Pause{ 0x4C2860 };

	// Sounds
	WEAK symbol<void __cdecl(
		const snd_alias_t* alias,
		const char* filename,
		int size
	)> SND_AliasGetFileName{ 0x5050A0 };

	// Console
	WEAK symbol<field_t> g_consoleField{ 0xC72280 };
	WEAK symbol<void __cdecl(field_t*)> Field_Clear{ 0x50DB60 };
	WEAK symbol<void __cdecl(void)> Con_CancelAutoComplete{ 0x51B6B0 };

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

	// Dvars
	WEAK symbol<unsigned int __cdecl(const char*)> GetDvarInt{ 0x636670 };
	WEAK symbol<const char* __cdecl(const char*)> GetDvarString{ 0x57FF80 };
	WEAK symbol<bool __cdecl(const char*)> GetDvarBool{ 0x68B030 };
	WEAK symbol<double __cdecl(const char*)> GetDvarFloat{ 0x561EB0 };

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

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		DvarType type,
		unsigned __int16 flags,
		DvarValue value,
		DvarLimits domain,
		const char* description
	)> Dvar_RegisterVariant{ 0x862D70 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		const char* value,
		unsigned __int16 flags,
		const char* description
	)> RegisterDvarString{ 0x59B3B0 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		int value,
		int min,
		int max,
		unsigned __int16 flags,
		const char* description
	)> RegisterDvarInt{ 0x651910 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		float value,
		float min,
		float max,
		unsigned __int16 flags,
		const char* description
	)> RegisterDvarFloat{ 0x679020 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		bool value,
		unsigned __int16 flags,
		const char* description
	)> RegisterDvarBool{ 0x45BB20 };

	WEAK symbol<dvar_s* __cdecl(
		const char* dvarName,
		const char** valueList,
		int defaultIndex,
		unsigned int flags,
		const char* description
	)> RegisterDvarEnum{ 0x51BD00 };

	WEAK symbol<dvar_s* __cdecl(const char* dvarName)> GetDvar{ 0x5AE810 };

	// misc game values
	WEAK symbol<int> G_EntitiesAllocated{ 0x1C0314C };
	WEAK symbol<int> Num_SnapshotEntities{ 0x286D034 };
	WEAK symbol<int> G_CurrentEntities{ 0x29A5608 };
	WEAK symbol<int> G_LevelID{ 0x2F67B6C };
	WEAK symbol<int> G_LevelTime{ 0x1A79870 };
	WEAK symbol<const char*> G_LanguageName{ 0x276C0D0 };
	WEAK symbol<int> GamePaused{ 0xc902b4 };
	WEAK symbol<const char*> g_fileName{ 0xC7934C };

	// Font registering
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont_FastFile{ 0x6D30B0 };
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont_LoadObj{ 0x6D3010 };
	WEAK symbol<Font_s* __cdecl(const char*, int)> R_RegisterFont{ 0x4DD5F0 };

	// Drawing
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

	// Game Window
	WEAK symbol<int> WindowWidth{ 0x39660E0 };
	WEAK symbol<int> WindowHeight{ 0x39660E4 };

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
	WEAK symbol<const char*> G_WindowTitle{ 0x9D839C };

} // game