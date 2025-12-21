#include <std_include.hpp>

#include "label.hpp"

namespace settings
{
	void Label::render()
	{
		const auto& name = this->get_name();
		ImGui::SeparatorText(name.c_str());
	}
}
