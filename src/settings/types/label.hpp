#pragma once

#include <std_include.hpp>

#include "settings/settings.hpp"

namespace settings
{
	class Label final : public Setting
	{
	public:
		Label(const std::string name)
			: Setting(name, "", nullptr)
		{
			this->has_dvar_ = false;
		}

		void render() override;
	};
}
