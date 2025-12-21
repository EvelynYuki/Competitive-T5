#pragma once

#include <std_include.hpp>

#include "settings/settings.hpp"

namespace settings
{
	class Button final : public Setting
	{
	public:
		Button(
			const std::string name,
			const std::string description,
			const std::function<void()> on_click,
			const float width = 150.0f,
			const float height = 30.0f
		) : Setting(name, description, nullptr)
		{
			this->width_ = width;
			this->height_ = height;
			this->on_click_ = on_click;
			this->has_dvar_ = false;
		}

		void render() override;

	private:
		float width_;
		float height_;
		std::function<void()> on_click_;
	};
}
