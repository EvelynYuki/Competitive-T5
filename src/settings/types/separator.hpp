#pragma once

#include <std_include.hpp>

#include "settings/settings.hpp"

namespace settings
{
	class Separator final : public Setting
	{
	public:
		Separator(const std::string name)
			: Setting(name, "", nullptr)
		{
			this->has_dvar_ = false;
		}

		void render() override;
	};
}
