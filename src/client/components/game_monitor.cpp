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
			});

			// dog and doc round start
			sound_monitor::add_listener("mus_zombie_dog_start", []() {
				round_number++;
				track_special_round();
			});

			// monkey round start
			sound_monitor::add_listener("zmb_ape_intro_sonicboom_fnt", []() {
				if (*game::G_LevelID != COSMODROME_ID)
				{
					return;
				}

				round_number++;
				track_special_round();
			});
		}
	}

	void draw_special_rounds()
	{
		ImGui::Separator();
		ImGui::Spacing();

		if (special_rounds.empty())
		{
			ImGui::Text("There have not been any special rounds yet.");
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
	
	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			scheduler::loop(check_for_restarts, scheduler::async);
			add_round_listeners();
		}
	};
}

REGISTER_COMPONENT(game_monitor::component)