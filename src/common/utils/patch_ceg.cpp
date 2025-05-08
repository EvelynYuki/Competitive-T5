#include "patch_ceg.hpp"

#include "memory.hpp"

namespace utils {
	namespace ceg
	{
		/* from linkermod */
		void patch() {
			// Kill Steam DRM IPC creation
			utils::memory_ext::patch_bytes((void*)0x662F20, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x46C9A0, reinterpret_cast<const unsigned char*>("\xCC"), 1);
			utils::memory_ext::patch_bytes((void*)0x5F3290, reinterpret_cast<const unsigned char*>("\xCC"), 1);

			// Registry key checks
			utils::memory_ext::patch_bytes((void*)0x4DFD60, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x53F880, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5A5360, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4DFD60, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5A5360, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);

			// Single function, 32bit hash check
			utils::memory_ext::patch_bytes((void*)0x64F6A0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5614A0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x417360, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x56AB40, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x59BEB0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);

			// Direct ExitProcess() check
			utils::memory_ext::patch_bytes((void*)0x676740, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5DB020, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4F02C0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x572DF0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x679B40, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4BFB50, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4D4B80, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x501080, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5CAB50, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4C0DE0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);

			// Wrapper ExitProcess() check, executes
			// on certain days of the week
			utils::memory_ext::patch_bytes((void*)0x41CEB0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x41CF50, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x427E00, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x437350, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x444E80, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x449C30, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4545A0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x45C550, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x462B60, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4682B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x487D80, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x48C7B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4A9970, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4C3360, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4D9650, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x4E3860, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x515B20, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5268E0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x527200, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5474A0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x54F280, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x561410, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x59D820, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5A8800, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5B4330, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5D3F20, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x5EF2A0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x6099E0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x610A60, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x625500, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x625980, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x64FFB0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x662EC0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x662F80, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x671860, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x67B3B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x67D830, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x6857B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x68D300, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x68E8F0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);

			// Wrapper ExitProcess() check with HWBP detection,
			// executes on certain days of the week
			utils::memory_ext::patch_bytes((void*)0x9A23B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A23F0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A2430, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A2470, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A24B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A24F0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A2530, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A2570, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A25B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A25F0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A2630, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A2670, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A26B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A26F0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A2730, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A2770, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);

			// Direct HWBP check
			utils::memory_ext::patch_bytes((void*)0x9A2980, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A29B0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);
			utils::memory_ext::patch_bytes((void*)0x9A29E0, reinterpret_cast<const unsigned char*>("\xB8\x01\x00\x00\x00\xC3"), 6);

			// Detours::X86::DetourFunction((PBYTE)0x8EE640, (PBYTE)&sub_8EE640);  // Patch intentional nullptr
			utils::memory_ext::patch_nop((void*)0x8ee641, 12);

			// FixupFunction(0x0060CC10, 0x004F20F0);  // CEGObfuscate<LiveStats_Init> => LiveStats_Init
			// FixupFunction(0x0063DCC0, 0x0062DD40);  // CEGObfuscate<LiveStats_ResetStats> => LiveStats_ResetStats
			// FixupFunction(0x00580460, 0x0079E6D0);  // CEGObfuscate<Con_Restricted_SetLists> => Con_Restricted_SetLists
			utils::memory_ext::patch_jump((void*)0x60CC10, (void*)0x4F20F0);
			utils::memory_ext::patch_jump((void*)0x63DCC0, (void*)0x62DD40);
			utils::memory_ext::patch_jump((void*)0x580460, (void*)0x79E6D0);
		}
	} // ceg
};  // utils