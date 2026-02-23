#pragma once

namespace settings
{
	class Toggle final : public Setting
	{
	public:
		Toggle(const std::string name, const std::string description, const char* dvar)
			: Setting(name, description, dvar)
		{
		}

		void draw_ui_component() override;
		bool get() const;

		layout_type get_layout() const override
		{
			return layout_type::HALF;
		}

	private:
		void set(bool value);
	};
}
