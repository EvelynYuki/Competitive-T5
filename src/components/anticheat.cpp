#include <std_include.hpp>

#ifndef STEAM

namespace anticheat
{
	namespace
	{
		void set_pluto_dvars()
		{
			// anti splicing
			const auto* cg_drawIdentifier = game::Dvar_FindVar("cg_drawIdentifier");

			if (cg_drawIdentifier)
			{
				game::Dvar_SetBool(cg_drawIdentifier, true);
			}

			// hashes
			const auto* cg_flashScriptHashes = game::Dvar_FindVar("cg_flashScriptHashes");
			if (cg_flashScriptHashes)
			{
				game::Dvar_SetInt(cg_flashScriptHashes, 1);
			}
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			set_pluto_dvars();
		}

		void on_game_init([[maybe_unused]] int level_time, [[maybe_unused]] int restart) override
		{
			set_pluto_dvars();
		}
	};
}

REGISTER_COMPONENT(anticheat::component)
#endif
