#include <std_include.hpp>
#include "loader/component_loader.hpp"

namespace branding
{
	namespace
	{
		void patch_strings()
		{
			struct StringPatch
			{
				DWORD_PTR address;
				const char* str;
			}
			patches[] = {
				{ 0x9D839C, "T5-Mod SP " T5M_VERSION }, // window title
				{ 0x9C3FC4, "^2T5-Mod SP " T5M_VERSION "^3" }, // ingame console prefix
				{ 0x9D375C, "T5-Mod" } // zombies online motd orange text
			};

			DWORD oldProtect;
			for (const auto& patch : patches)
			{
				if (VirtualProtect((LPVOID)patch.address, strlen(patch.str) + 1, PAGE_EXECUTE_READWRITE, &oldProtect))
				{
					strcpy((char*)patch.address, patch.str);
					VirtualProtect((LPVOID)patch.address, strlen(patch.str) + 1, oldProtect, &oldProtect);
				}
			}
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			patch_strings();
		}
	};
}

REGISTER_COMPONENT(branding::component)
