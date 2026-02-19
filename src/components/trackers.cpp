#include <std_include.hpp>

#include "trackers.hpp"
#include "dvar_sync.hpp"

namespace trackers
{
	static game::dvar_s* pl_dropsGrabbed;
	static game::dvar_s* pl_claymoresCount;

	namespace
	{
		void register_syncs()
		{

		}
	}

	void register_settings()
	{
		static auto* trackers = new settings::Category("Trackers");
		settings::register_category(trackers);

		// reset
		{
			static auto* draw_reset = new settings::Toggle(
				"Reset/Black Screen",

				"Will display the following information:"
				"\n- nextSnapshotEntities value"
				"\n- Estimated time until reset occurs"
				"\n- Time the server has been alive for"
				"\n- Frame time, useful for the 25 day black screen",

				"cg_drawReset"
			);

			settings::register_setting(draw_reset, trackers);
		}

		// hunk
		{
			static auto* draw_mem_usage = new settings::Toggle(
				"Memory Usage (Hunk Error)",

				"Will display the following information:"
				"\n- Hunk high value"
				"\n- Hunk low value"
				"\n- Current MB in use"
				"\n- Peak MB used by the game",

				"cg_drawMemUsage"
			);

			settings::register_setting(draw_mem_usage, trackers);
		}

		// anims
		{
			static auto* draw_anim_usage = new settings::Toggle(
				"Anim Usage",

				"Will display the following information:"
				"\n- g_xAnimInfo value"
				"\n- g_xAnimInfo value peak",

				"cg_drawAnimInfo"
			);

			settings::register_setting(draw_anim_usage, trackers);
		}

		// entities
		{
			static auto* draw_ent_usage = new settings::Toggle(
				"Entity Usage (G_Spawn Error)",

				"Will display the following information:"
				"\n- Fake entities value"
				"\n- Fake entities value peak"
				"\n- Current entities count"
				"\n- Current entities count peak"
				"\n- Current entity handles value"
				"\n- Entity handles value peak",

				"cg_drawEntityUsage"
			);

			settings::register_setting(draw_ent_usage, trackers);
		}

		// variables
		{
			static auto* draw_script_usage = new settings::Toggle(
				"Script Usage (Box Error)",

				"Will display the following information:"
				"\n- Current GSC parent variables"
				"\n- GSC parent variables peak"
				"\n- Current GSC child variables"
				"\n- GSC child variables peak"
				"\n- Current GSC threads count"
				"\n- Current CSC parent variables"
				"\n- CSC parent variables peak"
				"\n- Current CSC child variables"
				"\n- CSC child variables peak"
				"\n- Current CSC threads count",

				"cg_drawScriptUsage"
			);

			settings::register_setting(draw_script_usage, trackers);
		}

		// memtree
		{
			static auto* draw_string_usage = new settings::Toggle(
				"String Usage (Memtree Error)",

				"Will display the following information:"
				"\n- Peak client memtree value"
				"\n- Peak server memtree value",

				"cg_drawStringUsage"
			);

			settings::register_setting(draw_string_usage, trackers);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			register_syncs();
		}
	};
}

REGISTER_COMPONENT(trackers::component)
