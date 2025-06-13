#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"
#include "sound_monitor.hpp"

namespace ingame_trackers
{
	namespace
	{
		std::vector<const char*> m_DropsGrabbed;
		int m_DropsSpawned = 0;

		void listen_for_drops()
		{
			// it got messy
			auto track_drop = [](const char* name)
			{
				return [name]()
				{
					m_DropsGrabbed.push_back(name);
				};
			};

			// on round starts, just clear the list automatically
			sound_monitor::add_listener("mus_zombie_round_start", []()
			{
				m_DropsGrabbed.clear();
				m_DropsSpawned = 0;
			});

			// drops spawned
			sound_monitor::add_listener("zmb_spawn_powerup", []()
			{
				m_DropsSpawned++;
			});

			// drops grabbed list
			sound_monitor::add_listener("zmb_vox_ann_maxammo",			track_drop("max"));
			sound_monitor::add_listener("zmb_vox_ann_doublepoints",		track_drop("2x"));
			sound_monitor::add_listener("zmb_vox_ann_carpenter",		track_drop("carp"));
			sound_monitor::add_listener("zmb_vox_ann_instakill",		track_drop("insta"));
			sound_monitor::add_listener("zmb_vox_ann_nuke",				track_drop("nuke"));
			sound_monitor::add_listener("zmb_vox_ann_firesale_short",	track_drop("sale"));
			sound_monitor::add_listener("zmb_vox_ann_death_machine",	track_drop("dm"));
		}

		float draw_gspawn(float y)
		{
			static char buffer[64];
			int num_entities = game::get_num_ents();

#if T5M_DEBUG == 2
			num_entities = 1024;
#endif

			// max is 1024
			snprintf(buffer, sizeof(buffer), "%d/1024", num_entities);
			y += game::draw_corner_text(y, game::label_text(buffer, "gspawn"));

			return y;
		}

		// todo: fix incrementing with non claymores
		float draw_claymores(float y)
		{
			static char buffer[32];
			int clays = game::get_claymore_count();

#if T5M_DEBUG == 2
			clays = 1000;
#endif

			snprintf(buffer, sizeof(buffer), "%d", clays);
			y += game::draw_corner_text(y, game::label_text(buffer, "claymores"));

			return y;
		}

		// todo: make this an estimate instead
		float draw_frame_time(float y)
		{
			static char buffer[64];

#if T5M_DEBUG == 2
			snprintf(buffer, sizeof(buffer), "%d/2147483647", 2147483647);
#else
			snprintf(buffer, sizeof(buffer), "%d/2147483647", *game::Com_FrameTime);
#endif

			y += game::draw_corner_text(y, game::label_text(buffer, "frame time"));
			return y;
		}

		float draw_box_error(float y)
		{
			static char vars_text[32];
			static char hits_text[32];

			int free_vars = game::get_free_variables();
			int used_vars = VAR_MAX - free_vars;
			int box_hits_left = static_cast<int>(free_vars / 9.25);

			// current variables
			snprintf(vars_text, sizeof(vars_text), "%d/%d", used_vars, VAR_MAX);
			y += game::draw_corner_text(y, game::label_text(vars_text, "client vars"));

			// hits left estimate
			snprintf(hits_text, sizeof(hits_text), "%d", box_hits_left);
			y += game::draw_corner_text(y, game::label_text(hits_text, "box hits left"));

			return y;
		}

		float draw_reset(float y)
		{
			//static char entities[64];
			//snprintf(entities, sizeof(entities), "%d/2147483647", *game::Num_SnapshotEntities);

			//y += game::draw_corner_text(y, game::label_text(entities, "entities"));
			y += game::draw_corner_text(y, game::label_text(game::get_reset_estimate(), "time til reset"));

			return y;
		}

		float draw_drops(float y)
		{
			// display how many have spawned this round
			static char drops_spawned[16];
			snprintf(drops_spawned, sizeof(drops_spawned), "%d", m_DropsSpawned);
			y += game::draw_corner_text(y, game::label_text(drops_spawned, "drops spawned"));

#if T5M_DEBUG == 2
			m_DropsGrabbed = { "max", "2x", "nuke", "insta", "carp" };
#endif

			// make sure the drops grabbed is not empty
			if (m_DropsGrabbed.empty())
			{
				y += game::draw_corner_text(y, game::label_text("none", "drops"));
				return y;
			}
			
			// calculate the total length
			size_t total_length = 0;
			for (const auto& drop : m_DropsGrabbed)
			{
				total_length += std::strlen(drop);
			}

			// add a "space" between each one
			total_length += 2 * (m_DropsGrabbed.size() - 1);

			// reserve the space we need
			std::string grabbed_drops;
			grabbed_drops.reserve(total_length);

			// display the drops grabbed in a list
			for (size_t i = 0; i < m_DropsGrabbed.size(); i++)
			{
				grabbed_drops.append(m_DropsGrabbed[i]);
				if (i != m_DropsGrabbed.size() - 1)
				{
					grabbed_drops.append(", ");
				}
			}

			y += game::draw_corner_text(y, game::label_text(grabbed_drops.c_str(), "drops"));
			return y;
		}

		void hk_CG_DrawUpperRightDebugInfo(int localClientNum)
		{
			game::ScreenPlacement* scrPlace = (game::ScreenPlacement*)0xC78E18;
			game::meminfo_t meminfo;
			float y = cg_debugInfoCornerOffset->current.vector[1];

			// vanilla fps counter
			if (cg_drawFPS->current.integer)
			{
				y = game::CG_DrawFPS(localClientNum, scrPlace, y, &meminfo);
			}

			// g_spawn
			if (game::GetDvarInt("cg_drawGSpawn") == 1)
			{
				y = draw_gspawn(y);
			}

			// claymore/betties counter
			if (game::GetDvarInt("cg_drawClaymores") == 1)
			{
				y = draw_claymores(y);
			}

			// frame time tracker
			if (game::GetDvarInt("cg_drawFrameTime") == 1)
			{
				y = draw_frame_time(y);
			}

			// reset tracker
			if (game::GetDvarInt("cg_drawReset") == 1)
			{
				y = draw_reset(y);
			}

			// box error tracker
			if (game::GetDvarInt("cg_drawBoxError") == 1)
			{
				y = draw_box_error(y);
			}

			// drops tracker
			if (game::GetDvarInt("cg_drawDrops") == 1)
			{
				y = draw_drops(y);
			}
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			listen_for_drops();

			// hook top right drawing function
			Detours::X86::DetourFunction(
				0x5BF0F0,
				(uintptr_t)hk_CG_DrawUpperRightDebugInfo
			);
		}
	};
}

REGISTER_COMPONENT(ingame_trackers::component)