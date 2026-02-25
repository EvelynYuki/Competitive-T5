#pragma once

namespace settings
{
	class Text final : public Setting
	{
	public:
		Text(const std::string name, const ImVec4 color = { 1.0f, 1.0f, 1.0f, 1.0f })
			: Setting(name, "", "")
		{
			this->has_dvar_ = false;
			this->color_ = color;
		}

		void draw_ui_component() override;

	private:
		ImVec4 color_;
	};
}
