#pragma once

#include <std_include.hpp>

#include "settings/settings.hpp"

namespace settings
{
	class ToggleSetting final : public Setting
	{
	public:
		ToggleSetting(const std::string& name, const std::string& description, game::dvar_s* dvar)
			: Setting(name, description, dvar) {}

		bool get() const
		{
			return this->get_dvar()->current.enabled;
		}

		void set(bool value)
		{
			const auto* dvar = this->get_dvar();
			game::Dvar_SetBool(dvar, value);
		}

		void render() override
		{
			const auto* name = this->get_name().c_str();
			auto value = this->get_dvar()->current.enabled;

			if (ImGui::Checkbox(name, &value))
			{
				this->get_dvar()->current.enabled = value;
			}

			if (ImGui::IsItemHovered())
			{
				const auto* description = this->get_description().c_str();
				ImGui::SetTooltip(description);
			}
		}
	};
}
