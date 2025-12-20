#include <std_include.hpp>

#include "slider.hpp"

namespace settings
{
	float Slider::get() const
	{
		return game::Dvar_GetFloat(this->get_dvar()->name);
	}

	void Slider::set(float value)
	{
		const auto* dvar = this->get_dvar();
		game::Dvar_SetFloat(dvar, value);
	}

	void Slider::render()
	{
		const auto& name = this->get_name();
		const auto* dvar = this->get_dvar();

		// do not change the min/max values
		auto value = this->get();
		const auto min = dvar->limits.value.min;
		const auto max = dvar->limits.value.max;

		// label
		ImGui::Text("%s", name.c_str());
		ImGui::PushItemWidth(COMPONENT_WIDTH);

		// slider input
		const std::string slider_id = "##" + name + "_slider";
		bool changed = ImGui::SliderFloat(slider_id.c_str(), &value, min, max, "%.1f");
		ImGui::PopItemWidth();

		// manual input to the right of the slider
		ImGui::SameLine();
		ImGui::PushItemWidth(COMPONENT_WIDTH);
		const std::string input_id = "##" + name + "_input";
		changed |= ImGui::InputFloat(input_id.c_str(), &value, this->step_, this->step_fast_, "%.1f");
		ImGui::PopItemWidth();

		// handle the change
		if (changed)
		{
			value = std::clamp(value, min, max);
			this->set(value);
		}
	}
}
