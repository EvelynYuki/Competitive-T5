#include <std_include.hpp>

#include "overlay/style.hpp"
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

		return game::funcs::Dvar_GetString(dvar->name);
	}

	void Choice::set(const char* value)
	{
		const auto* dvar = this->get_dvar();
		if (dvar)
		{
			game::funcs::Dvar_SetString(dvar, value);
		}
	}

	void Choice::draw_ui_component()
	{
		const auto& name = this->get_name();

		ImGui::TextUnformatted(name.c_str());
		ImGui::PushItemWidth(::overlay::style::scaled(this->width_));

		// get the current value index
		const auto* current = this->get();
		this->index_ = get_current_index(current, this->allowed_values_);
		const auto id = "##_" + this->get_id() + "_combo";

		for (size_t i = 0; i < label_keys_.size(); ++i)
		{
			labels_[i] = localization::translate(label_keys_[i].c_str());
		}

		if (ImGui::Combo(id.c_str(), &this->index_, labels_.data(), static_cast<int>(labels_.size())))
		{
			this->set(this->allowed_values_[this->index_]);
		}

		ImGui::PopItemWidth();
	}
}
