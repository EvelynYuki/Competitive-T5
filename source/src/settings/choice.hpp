#pragma once

namespace settings
{
	class Choice final : public Setting
	{
	public:
		Choice(
			const std::string name,
			const std::string description,
			const std::vector<const char*> allowed_values,
			const char* dvar,
			const float width = COMPONENT_WIDTH
		) : Setting(name, description, dvar)
		{
			allowed_values_ = allowed_values;
			width_ = width;
			for (const auto* value : allowed_values_)
			{
				label_keys_.emplace_back(std::string("choice.") + value);
			}
			labels_.resize(allowed_values_.size());
		}

		const char* get() const;

	private:
		void set(const char* value);
		void draw_ui_component() override;

	private:
		std::vector<const char*> allowed_values_{};
		std::vector<std::string> label_keys_;
		std::vector<const char*> labels_;
		int index_ = 0;
		float width_ = 0.0f;
	};
}
