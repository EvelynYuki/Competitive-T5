#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "components/scheduler.hpp"
#include "ff_checksum.hpp"
#include <utils/memory.hpp>
#include <utils/hook.hpp>

//
// re-enable the console since they took that away from us on Steam
//
namespace console
{
	namespace
	{
		void Con_ToggleConsole()
		{
			game::Field_Clear(game::g_consoleField);
			game::Con_CancelAutoComplete();

			game::g_consoleField->widthInPixels = 620;
			game::g_consoleField->charHeight = 16.0f;
			game::g_consoleField->fixedSize = true;

			*reinterpret_cast<bool*>(0xC6924C) = false;
			*reinterpret_cast<DWORD*>(0x2910160) ^= 1;
		}

		int nullsub(int arg)
		{
			return 0;
		}

		void null_call() { }

		enum class PrintColor
		{
			Default,
			Yellow,
			Red
		};

		void print_internal(int channel, PrintColor color, const char* fmt, va_list args)
		{
			if (channel >= 31)
			{
				return;
			}

			char buffer[4096];
			char final_buffer[4096 + 4]; // extra space for ^X prefix

			_vsnprintf(buffer, sizeof(buffer), fmt, args);
			buffer[sizeof(buffer) - 1] = '\0';

			// add color prefix for the ingame console
			auto color_code = "";
			switch (color)
			{
				case PrintColor::Yellow:
					color_code = "^3";
					break;

				case PrintColor::Red:
					color_code = "^1";
					break;

				default:
					break;
			}

			snprintf(final_buffer, sizeof(final_buffer), "%s%s", color_code, buffer);

			// process fastfile loads
			constexpr char prefix[] = "Loading fastfile '";
			if (!strncmp(buffer, prefix, sizeof(prefix) - 1))
			{
				char* start = buffer + (sizeof(prefix) - 1);
				if (char* end = strchr(start, '\'')) *end = '\0';
				ff_checksum::process_fastfile(start);
			}

			game::PrintToConsole(channel, final_buffer, 0);

#if T5M_DEBUG == 1
			//
			// external console printing
			//

			// get the current console info
			const HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
			CONSOLE_SCREEN_BUFFER_INFO buffer_info;

			// save current color
			GetConsoleScreenBufferInfo(console_handle, &buffer_info);

			switch (color)
			{
				case PrintColor::Yellow:
					SetConsoleTextAttribute(console_handle, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
					break;
				
				case PrintColor::Red:
					SetConsoleTextAttribute(console_handle, FOREGROUND_RED | FOREGROUND_INTENSITY);
					break;
				
				default:
					break;
			}

			printf("%s", buffer);

			// restore original color
			SetConsoleTextAttribute(console_handle, buffer_info.wAttributes);
#endif
		}

		void hk_Com_Printf(int channel, const char* fmt, ...)
		{
			va_list args;
			va_start(args, fmt);
			print_internal(channel, PrintColor::Default, fmt, args);
			va_end(args);
		}

		void hk_Com_PrintWarning(int channel, const char* fmt, ...)
		{
			va_list args;
			va_start(args, fmt);
			print_internal(channel, PrintColor::Yellow, fmt, args);
			va_end(args);
		}

		void hk_Com_PrintError(int channel, const char* fmt, ...)
		{
			va_list args;
			va_start(args, fmt);
			print_internal(channel, PrintColor::Red, fmt, args);
			va_end(args);
		}

		void(__cdecl* o_Console_Key)(int localClientNum, int key);
		void hk_Console_Key(int localClientNum, int key)
		{
			// enter pressed, sending a command
			if (key == 13)
			{
				char* buffer = game::g_consoleField->buffer;

				// check if the start of the buffer meets the conditions
				const bool normal_slash = buffer[0] == '/';
				const bool double_slash = buffer[0] == '\\';
				const bool is_blank = buffer[0] == '\0';

				if (!normal_slash && !double_slash && !is_blank)
				{
					const size_t buffer_length = strlen(buffer);
					if (buffer_length < 255)
					{
						memmove(buffer + 1, buffer, buffer_length + 1);
						buffer[0] = '/'; // add the slash
					}
				}
			}

			// call the original
			o_Console_Key(localClientNum, key);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			// fix "/" requirement to run console commands
			// does remove the chat messages from console though
			o_Console_Key = reinterpret_cast<decltype(o_Console_Key)>(
				Detours::X86::DetourFunction(0x511EE0, reinterpret_cast<uintptr_t>(hk_Console_Key))
			);

			// fix various crashes with the console
			Detours::X86::DetourFunction(0x7D9590, reinterpret_cast<uintptr_t>(&nullsub));
			Detours::X86::DetourFunction(0x674C20, reinterpret_cast<uintptr_t>(&nullsub));

			// show suggestions
			utils::memory::patch_nop(0x5f5D4E, 2);
			utils::memory::patch_nop(0x610A94, 2);
			utils::memory::patch_nop(0x82EE63C, 6);

			// toggle console is removed so replace calls to it
			utils::memory::patch_call(0x587DC8,
				reinterpret_cast<unsigned int>(Con_ToggleConsole));
			utils::memory::patch_call(0x587633,
				reinterpret_cast<unsigned int>(Con_ToggleConsole));
			utils::memory::patch_bytes(0x58761C, "\xEB", 1);

			// allow commands to be used ("#dcr#" check)
			utils::memory::patch_nop(0x829B42, 5);

			// allow console to be opened during cinematics
			utils::memory::patch_nop(0x570130, 10); // CL_MapLoading
			utils::memory::patch_nop(0x51B0BD, 5);  // CL_InitCGame
			utils::memory::patch_nop(0x445AA1, 5);  // CL_ParseGamestate

			// remove spam due to disconnecting from activision
			utils::memory::patch_call(0x887575,
				reinterpret_cast<unsigned int>(null_call)); // "Party_StopParty"
			utils::memory::patch_call(0x43C6DB,
				reinterpret_cast<unsigned int>(null_call)); // "Clearing migration data\n"
			utils::memory::patch_call(0x51B809,
				reinterpret_cast<unsigned int>(null_call)); // "Failed to log on.\n"
			utils::memory::patch_call(0x659EDC,
				reinterpret_cast<unsigned int>(null_call)); // "Live_UpdateUiPopup: %s\n"

			// redirect printing to external console
			// also fixes potential va_end leak
			Detours::X86::DetourFunction(0x43BF30, reinterpret_cast<uintptr_t>(hk_Com_Printf));
			Detours::X86::DetourFunction(0x51CE50, reinterpret_cast<uintptr_t>(hk_Com_PrintWarning));
			Detours::X86::DetourFunction(0x5DFC40, reinterpret_cast<uintptr_t>(hk_Com_PrintError));

			// get rid of the annoying "could not load ..." printing
			utils::memory::patch_call(0x7a2e9b,
				reinterpret_cast<unsigned int>(null_call));
			utils::memory::patch_call(0x7a2e82,
				reinterpret_cast<unsigned int>(null_call));
			utils::memory::patch_call(0x7a2ec6,
				reinterpret_cast<unsigned int>(null_call));
			utils::memory::patch_call(0x7a2e3c,
				reinterpret_cast<unsigned int>(null_call));
			utils::memory::patch_call(0x7a499b,
				reinterpret_cast<unsigned int>(null_call));

			// stop printing of script paths when loading a zone
			utils::memory::patch_call(0x4775e7,
				reinterpret_cast<unsigned int>(null_call));
			utils::memory::patch_call(0x477602,
				reinterpret_cast<unsigned int>(null_call));
			utils::memory::patch_call(0x5efd7d,
				reinterpret_cast<unsigned int>(null_call));

			// stop printing of ai path finding failures
			utils::memory::patch_call(0x7bb4d0,
				reinterpret_cast<unsigned int>(null_call));

			// stop printing of "no such bone tag" for weapons
			utils::memory::patch_call(0x5b0d3a,
				reinterpret_cast<unsigned int>(null_call));
		}

		void post_load() override
		{
			//game::Cmd_RemoveCommand("loadzone");
		}
	};
}

REGISTER_COMPONENT(console::component)