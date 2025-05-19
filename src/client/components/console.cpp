#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/memory.hpp>

//
// re-enable the console since they took that away from us on Steam
//
namespace enable_console
{
	namespace
	{
#define CLIENT_ENTRY_SIZE 0xC

#define DAT_0243faf4_ADDRESS   0x243faf4  // Base pointer array for clients' command buffers
#define DAT_0243faf8_ADDRESS   0x243faf8  // Maximum sizes array for clients' command buffers
#define DAT_0243fafc_ADDRESS   0x243fafc  // Current offsets array for clients' command buffers

#define CMD_BUFFER_BASE_ARRAY    ((intptr_t*)DAT_0243faf4_ADDRESS)
#define CMD_BUFFER_MAX_ARRAY     ((int*)DAT_0243faf8_ADDRESS)
#define CMD_BUFFER_OFFSET_ARRAY  ((int*)DAT_0243fafc_ADDRESS)

		void __cdecl Cbuf_AddText(int client_num, const char* text)
		{
			game::Cbuf_Lock(0x35);

			// If text is NULL, unlock and return.
			if (text == NULL)
			{
				game::Cbuf_Unlock(0x35); // Originally: FUN_0056d400(0x35)
				return;
			}

			const char* temp_text = text;

			// Special-case check:
			// If the first character is 'p' or 'P', and the second character is greater
			// than '/' but less than '1', and the first character is a space, then enter an infinite loop.
			if (((*temp_text == 'p' || *temp_text == 'P') && (temp_text[1] > '/')) &&
				(temp_text[1] < '1' && (*temp_text == ' ')))
			{
				for (;;)
				{
					; // Infinite loop.
				}
			}

			// Compute the length of the input text manually.
			int textLen = 0;
			while (temp_text[textLen] != '\0')
			{
				textLen++;
			}

			// Retrieve the maximum buffer size and the current offset for this client.
			int maxBufferSize = CMD_BUFFER_MAX_ARRAY[client_num];
			int currentPosition = CMD_BUFFER_OFFSET_ARRAY[client_num];

			// Check for a buffer overflow condition.
			if (maxBufferSize <= currentPosition + textLen)
			{
				game::Com_Printf(0x10, "Cbuf_AddText: overflow\n");
				game::Cbuf_Unlock(0x35); // Originally: FUN_0056d400(0x35)
				return;
			}

			// Calculate the destination address:
			//   CMD_BUFFER_BASE_ARRAY[client_num] holds an address (the base pointer for the client's buffer).
			//   Add the current offset to obtain the target location.
			char* dest = (char*)(CMD_BUFFER_BASE_ARRAY[client_num] + currentPosition);

			// Copy the text, including the terminating null character.
			for (int i = 0; i <= textLen; i++)
			{
				dest[i] = temp_text[i];
			}

			// Update the current offset in the client's command buffer.
			CMD_BUFFER_OFFSET_ARRAY[client_num] = currentPosition + textLen;

			// Unlock the command buffer (exit the critical section)
			game::Cbuf_Unlock(0x35); // Originally: FUN_0056d400(0x35)
		}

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
			// force commands to have slashes
			Detours::X86::DetourFunction(0x49b930, (uintptr_t)&Cbuf_AddText);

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
		}
	};
}

REGISTER_COMPONENT(enable_console::component)