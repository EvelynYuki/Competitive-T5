#pragma once

#include <std_include.hpp>

#include "settings/settings.hpp"

namespace settings
{
	class Toggle final : public Setting
	{
	public:
		Toggle(const std::string name, const std::string description, game::dvar_s* dvar)
			: Setting(name, description, dvar)
		{
		}

		void render() override;

	private:
		bool get() const;
		void set(bool value);
	};
}
