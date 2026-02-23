#include <std_include.hpp>

#include "slider.hpp"

namespace settings
{
	int Slider::get() const
	{
		return game::get_dvar_int(this->get_dvar()->name);
	}

	void Slider::set(int value)
	{
		const auto* dvar = this->get_dvar();
		game::Dvar_SetInt(dvar, value);
	}

	void Slider::draw_ui_component()
	{
		const auto& name = this->get_name();
		const auto& description = this->get_description();
		const auto* dvar = this->get_dvar();
		auto value = this->get();

		// do not change the min/max values
		const auto min = dvar->limits.integer.min;
		const auto max = dvar->limits.integer.max;

		// label
		ImGui::Text(name.c_str());
		if (!description.empty() && ImGui::IsItemHovered())
		{
			ImGui::SetTooltip(description.c_str());
		}

		ImGui::PushItemWidth(COMPONENT_WIDTH);

		// slider input
		const auto slider_id = "##_" + this->get_id() + "_slider";
		auto changed = ImGui::SliderInt(slider_id.c_str(), &value, min, max);
		ImGui::PopItemWidth();

		// manual input to the right of the slider
		ImGui::SameLine();
		ImGui::PushItemWidth(COMPONENT_WIDTH);

		const auto input_id = "##_" + this->get_id() + "_input";
		changed |= ImGui::InputInt(input_id.c_str(), &value, this->step_, this->step_fast_);
		ImGui::PopItemWidth();

		// handle the change
		if (changed)
		{
			value = std::clamp(value, min, max);
			this->set(value);
		}
	}
}
