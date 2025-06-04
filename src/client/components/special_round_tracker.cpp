#include <std_include.hpp>

#include "special_round_tracker.hpp"

namespace special_round_tracker
{
	std::unordered_set<int> insta_rounds = {
		163, 165, 167, 169, 171, 173, 175, 177, 179, 181, 183, 185, 188, 189, 191, 194, 196,
		197, 199, 202, 204, 205, 207, 210, 211, 214, 216, 217, 219, 222, 224, 225, 228, 229,
		231, 234, 236, 237, 239, 242, 243, 246, 248, 249, 252, 253, 255, 258, 259
	};

	std::vector<int> special_rounds;

	namespace
	{
		bool is_insta(int round_number)
		{
			return insta_rounds.contains(round_number);
		}
	}

	void track_special_round(int round_number)
	{
		special_rounds.push_back(round_number);
	}

	void clear_tracked_rounds()
	{
		special_rounds.clear();
	}

	void draw_special_rounds()
	{
		ImGui::Separator();
		ImGui::Spacing();

		if (special_rounds.empty())
		{
			ImGui::Text("There have not been any special rounds to track yet.");
			return;
		}

		int index = 0;
		int total = static_cast<int>(special_rounds.size());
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
			if (index % 7 != 0)
			{
				ImGui::SameLine();
			}
		}
	}
}