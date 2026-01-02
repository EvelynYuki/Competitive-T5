#include <std_include.hpp>

#include "color.hpp"

namespace settings
{
	namespace
	{
		bool compare_colors(color_value_t a, color_value_t b)
		{
			return a.r != b.r || a.g != b.g || a.b != b.b || a.a != b.a;
		}
	}

	color_value_t Color::get() const
	{
		float color[4]{};
		game::Dvar_GetUnpackedColor(this->get_dvar(), color);

		const auto r = color[0];
		const auto g = color[1];
		const auto b = color[2];
		const auto a = color[3];

		return { r, g, b, a };
	}

	void Color::set(color_value_t value)
	{
		const auto* dvar = this->get_dvar();
		game::Dvar_SetColor(dvar, value.r, value.g, value.b, value.a);
	}

	void Color::render()
	{
		const auto& name = this->get_name();
		auto value = this->get();

		ImGui::Spacing();
		ImGui::Text(name.c_str());

		static float color[4] = { value.r, value.g, value.b, value.a };
		const auto id = "##_" + this->get_id() + "_color";

		if (ImGui::ColorEdit4(id.c_str(), color))
		{
			color_value_t next = { color[0], color[1], color[2], color[3] };
			const auto changed = compare_colors(value, next);

			if (changed)
			{
				this->set({ color[0], color[1], color[2], color[3] });
			}
		}
	}
}
