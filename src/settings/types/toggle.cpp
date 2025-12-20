#include <std_include.hpp>

#include "toggle.hpp"

namespace settings
{
	bool Toggle::get() const
	{
		return game::Dvar_GetBool(this->get_dvar()->name);
	}

	void Toggle::set(bool value)
	{
		const auto* dvar = this->get_dvar();
		game::Dvar_SetBool(dvar, value);
	}

	void Toggle::render()
	{
		const auto& name = this->get_name();
		auto value = this->get();

		if (ImGui::Checkbox(name.c_str(), &value))
		{
			this->set(value);
		}
	}
}
