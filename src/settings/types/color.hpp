#pragma once

#include <std_include.hpp>

#include "settings/settings.hpp"

namespace settings
{
	struct color_value_t
	{
		float r;
		float g;
		float b;
		float a;
	};

	class Color final : public Setting
	{
	public:
		Color(const std::string name, const std::string description, game::dvar_s* dvar)
			: Setting(name, description, dvar)
		{
		}

		void render() override;

	private:
		color_value_t get() const;
		void set(color_value_t value);
	};
}
