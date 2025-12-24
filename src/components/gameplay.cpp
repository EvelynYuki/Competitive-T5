#include <std_include.hpp>

#include "dvars.hpp"

namespace gameplay
{
	namespace
	{
		void sync_gameplay_dvars()
		{
			// fixed backspeed
			{
				dvar_sync::register_sync<float>(
					game::player_backSpeedScale, []
					{
						return dvars::pl_fixedBackspeed->current.enabled ? 1.0f : 0.7f;
					}
				);

				dvar_sync::register_sync<float>(
					game::player_strafeSpeedScale, []
					{
						return dvars::pl_fixedBackspeed->current.enabled ? 1.0f : 0.8f;
					}
				);
			}

			// knife lunge
			dvar_sync::register_sync<bool>(
				game::aim_automelee_enabled, []
				{
					return dvars::pl_enableKnifeLunge->current.enabled;
				}
			);

			// mule kick
			dvar_sync::register_sync<const char*>(
				game::Dvar_FindVar("scr_zm_extra_perk_all"), []
				{
					return dvars::pl_enableMuleKick->current.enabled ? "1" : "0";
				}
			);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			sync_gameplay_dvars();
		}
	};
}

REGISTER_COMPONENT(gameplay::component)
