#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "component/scheduler.hpp"

#include <utils/memory.hpp>

//
// stops vanilla gsc from resetting the fov
//
namespace fov_reset_fix
{
	namespace
	{
		void Dvar_SetFromStringByName(const char* dvar_name, const char* value)
		{
			// the game never sets these to anything but 65, so just check against that
			if (dvar_name && value)
			{
				if (!_stricmp(dvar_name, "cg_fov") && !_stricmp(value, "65"))
				{
					return;
				}

				if (!_stricmp(dvar_name, "cg_default_fov") && !_stricmp(value, "65"))
				{
					return;
				}
			}

			// let it get set then, its probably from a mod of some kind
			game::Dvar_SetFromStringByNameFromSource(dvar_name, value, game::DVAR_SOURCE_INTERNAL, 0);
		}
	}

	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			Detours::X86::DetourFunction(0x62A0B0, (uintptr_t)&Dvar_SetFromStringByName);
		}
	};
}

REGISTER_COMPONENT(fov_reset_fix::component)