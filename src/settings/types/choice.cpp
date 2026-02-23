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
		const auto* dvar = this->get_dvar();

		if (!dvar)
		{
			return {};
		}

		return game::Dvar_GetString(dvar->name);
	}

	void Choice::set(const char* value)
	{
		const auto* dvar = this->get_dvar();
		if (dvar)
		{
			game::Dvar_SetString(dvar, value);
		}
	}

	void Choice::draw_ui_component()
	{
		// choices will need a label
		const auto& name = this->get_name();
		const auto& description = this->get_description();

		ImGui::Text(name.c_str());
		if (!description.empty() && ImGui::IsItemHovered())
		{
			ImGui::SetTooltip(description.c_str());
		}

		// force default width
		ImGui::PushItemWidth(this->width_);

		// get the current value index
		const auto* current = this->get();
		this->index_ = get_current_index(current, this->allowed_values_);
		const auto id = "##_" + this->get_id() + "_combo";

		// combo box
		if (ImGui::Combo(id.c_str(), &this->index_, this->allowed_values_.data(), this->allowed_values_.size()))
		{
			this->set(this->allowed_values_[this->index_]);
		}

		ImGui::PopItemWidth();
	}
}
