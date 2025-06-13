#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "scheduler.hpp"
#include "game_monitor.hpp"
#include "sound_monitor.hpp"

namespace game_monitor
{
	int round_number = 0;

	std::unordered_set<int> insta_rounds = {
		163, 165, 167, 169, 171, 173, 175, 177, 179, 181, 183, 185, 188, 189, 191, 194, 196,
		197, 199, 202, 204, 205, 207, 210, 211, 214, 216, 217, 219, 222, 224, 225, 228, 229,
		231, 234, 236, 237, 239, 242, 243, 246, 248, 249, 252, 253, 255, 258, 259
	};

	std::vector<int> special_rounds;

	std::vector<std::string> drops_grabbed;

	//int drops_spawned = 0;

	namespace
	{
		int last_level_time = 0;

		void check_for_restarts()
		{
			// get level time
			int level_time = *game::G_LevelTime;

			// reset timer on level restart
			if (level_time < last_level_time)
			{
				last_level_time = level_time;
				round_number = 0;
				component_loader::level_restart();
				return;
			}

			// set the last level time
			last_level_time = level_time;
		}

		bool is_insta(int round_number)
		{
			return insta_rounds.contains(round_number);
		}

		void track_special_round()
		{
			special_rounds.push_back(round_number);
		}

		void add_round_listeners()
		{
			// normal round start
			sound_monitor::add_listener("mus_zombie_round_start", []() {
				round_number++;
				drops_grabbed.clear();
				//drops_spawned = 0;
			});

			// dog and doc round start
			sound_monitor::add_listener("mus_zombie_dog_start", []() {
				round_number++;
				track_special_round();
				drops_grabbed.clear();
				//drops_spawned = 0;
			});

			// monkey round start
			sound_monitor::add_listener("zmb_ape_intro_sonicboom_fnt", []() {
				if (*game::G_LevelID != COSMODROME_ID)
				{
					return;
				}

				round_number++;
				track_special_round();
				drops_grabbed.clear();
				//drops_spawned = 0;
			});
		}

		void add_drop_listeners()
		{
			// not sure how we feel about this one just yet
			/*sound_monitor::add_listener("zmb_spawn_powerup", []() {
				drops_spawned++;
			});*/

			// max
			sound_monitor::add_listener("zmb_vox_ann_maxammo", []() {
				drops_grabbed.push_back("Max Ammo");
			});

			// 2x
			sound_monitor::add_listener("zmb_vox_ann_doublepoints", []() {
				drops_grabbed.push_back("Double Points");
			});

			// carps
			sound_monitor::add_listener("zmb_vox_ann_carpenter", []() {
				drops_grabbed.push_back("Carpenter");
			});

			// insta
			sound_monitor::add_listener("zmb_vox_ann_instakill", []() {
				drops_grabbed.push_back("Insta Kill");
			});

			// nuke
			sound_monitor::add_listener("zmb_vox_ann_nuke", []() {
				drops_grabbed.push_back("Nuke");
			}); 

			// fire sale
			sound_monitor::add_listener("zmb_vox_ann_firesale_short", []() {
				drops_grabbed.push_back("Fire Sale");
			});

			// dm
			sound_monitor::add_listener("zmb_vox_ann_death_machine", []() {
				drops_grabbed.push_back("Death Machine");
			});
		}
	}

	void draw_special_rounds()
	{
		ImGui::Separator();
		ImGui::Spacing();

		if (special_rounds.empty())
		{
			ImGui::Text("There have not been any special rounds to track yet.");
			ImGui::Separator();
			ImGui::Spacing();
			return;
		}

		int index = 0;
		int total = static_cast<int>(special_rounds.size());
		int rounds_per_line = 7;
		for (int sr : special_rounds)
		{
			// get information about the round
			bool missed = is_insta(sr);
			std::string round_str = std::to_string(sr);
			
			// mark missed instas with an *
			if (missed)
			{
				round_str += "*";
			}

			// add comma after
			if (index < total - 1)
			{
				round_str += ",";
			}

			// draw the round
			ImGui::Text("%s", round_str.c_str());

			index++;

			// obviously we need to somehow separate these
			if (index % rounds_per_line != 0)
			{
				ImGui::SameLine();
			}
		}

		ImGui::NewLine();
		ImGui::Separator();
		ImGui::Spacing();
	}

	void draw_drops_grabbed()
	{
		ImGui::Separator();
		ImGui::Spacing();

		if (drops_grabbed.empty())
		{
			ImGui::Text("There have not been any drops grabbed this round yet.");
			return;
		}

		int index = 0;
		int total = static_cast<int>(drops_grabbed.size());

		//ImGui::Text("Drops spawned this round: %i", drops_spawned);
		ImGui::Text("Drops grabbed this round: %i", total);

		// wrap the text
		ImGui::PushTextWrapPos(0.0f);
		for (std::string drop : drops_grabbed)
		{
			// add comma after
			if (index < total - 1)
			{
				drop += ",";
			}

			// draw the drop
			ImGui::Text("%s", drop.c_str());
			ImGui::SameLine();

			index++;
		}
		ImGui::PopTextWrapPos();

		ImGui::NewLine();
		ImGui::Separator();
		ImGui::Spacing();
	}
	
	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			scheduler::loop(check_for_restarts, scheduler::async);
			add_round_listeners();
			add_drop_listeners();
		}

		void level_restart() override
		{
			special_rounds.clear();
			drops_grabbed.clear();
			//int drops_spawned = 0;
		}
	};
}

REGISTER_COMPONENT(game_monitor::component)