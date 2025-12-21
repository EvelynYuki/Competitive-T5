#include <std_include.hpp>

#include "choice.hpp"

namespace settings
{
	namespace
	{
		int get_current_index(const char* current, std::vector<const char*>& allowed_values)
		{
			for (size_t i = 0; i < allowed_values.size(); i++)
			{
				if (std::strcmp(current, allowed_values[i]) == 0)
				{
					return static_cast<int>(i);
				}
			}

			return 0;
		}
	}

	const char* Choice::get() const
	{
		return game::Dvar_GetString(this->get_dvar()->name);
	}

	void Choice::set(const char* value)
	{
		const auto* dvar = this->get_dvar();
		game::Dvar_SetString(dvar, value);
	}

	void Choice::render()
	{
		// choices will need a label
		const auto& name = this->get_name();
		ImGui::Text("%s", name.c_str());

		// force default width
		ImGui::PushItemWidth(COMPONENT_WIDTH);

		// get the current value index
		const char* current = this->get();
		index_ = get_current_index(current, allowed_values_);
		const std::string id = "##" + name + "_combo";

		// combo box
		if (ImGui::Combo(id.c_str(), &index_, allowed_values_.data(), allowed_values_.size()))
		{
			this->set(allowed_values_[index_]);
		}

		ImGui::PopItemWidth();
	}
}
