#include <std_include.hpp>

#include "text.hpp"

namespace settings
{
	void Text::draw_ui_component()
	{
		const auto& text = this->get_name();
		const auto& col = this->color_;
		ImGui::TextColored(col, text.c_str());
	}
}
