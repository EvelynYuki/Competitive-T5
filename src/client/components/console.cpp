#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/memory.hpp>
#include <utils/hook.hpp>

//
// re-enable the console since they took that away from us on Steam
//
namespace enable_console
{
	namespace
	{
		// /client/cl_console.cpp:2568
		bool Con_HasActiveAutoComplete()
		{
			// return conDrawInputGlob.matchIndex >= 0 && conDrawInputGlob.autoCompleteChoice[0];
			return (*(int*)0xC48A48 >= 0 && ((BYTE*)0xC48A08)[0]);
		}

		// /client/cl_console.cpp:289
		void Con_ToggleConsole()
		{
			game::Field_Clear(game::g_consoleField);
			game::Con_CancelAutoComplete();

			game::g_consoleField->widthInPixels = 620;
			game::g_consoleField->charHeight = 16.0f;
			game::g_consoleField->fixedSize = true;

			*(bool*)0xC6924C = false;
			*(DWORD*)0x2910160 ^= 1;
		}

		int nullsub(int arg)
		{
			return 0;
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// fix crashes on moon
			Detours::X86::DetourFunction(0x7D9590, (uintptr_t)&nullsub);
			Detours::X86::DetourFunction(0x674C20, (uintptr_t)&nullsub);

			// show suggestions
			utils::memory::patch_nop(0x5f5D4E, 2);
			utils::memory::patch_nop(0x610A94, 2);
			utils::memory::patch_nop(0x82EE63C, 6);

			// toggle console is removed so replace calls to it
			utils::memory::patch_call(0x587DC8, reinterpret_cast<unsigned int>(Con_ToggleConsole));
			utils::memory::patch_call(0x587633, reinterpret_cast<unsigned int>(Con_ToggleConsole));
			utils::memory::patch_bytes(0x58761C, "\xEB", 1); // jmp

			// allow commands to be used
			utils::memory::patch_nop(0x829B42, 5);

			// allows console to be opened during loading screens
			utils::memory::patch_nop(0x570130, 10); // CL_MapLoading
			utils::memory::patch_nop(0x51B0BD, 5);  // CL_InitCGame
			utils::memory::patch_nop(0x445AA1, 5);  // CL_ParseGamestate

			// TODO: make it so we dont have to run commands with "/"
		}
	};
}

REGISTER_COMPONENT(enable_console::component)