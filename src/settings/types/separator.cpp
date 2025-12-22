#include <std_include.hpp>

#include "separator.hpp"

namespace settings
{
	void Separator::render()
	{
		const auto& name = this->get_name();
		ImGui::SeparatorText(name.c_str());
	}
}
