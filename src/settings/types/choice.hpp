#pragma once

#include <std_include.hpp>

#include "settings/settings.hpp"

namespace settings
{
	class Choice final : public Setting
	{
	public:
		Choice(
			const std::string name,
			const std::string description,
			const std::vector<const char*> allowed_values,
			game::dvar_s* dvar
		) : Setting(name, description, dvar)
		{
			allowed_values_ = allowed_values;
		}

		const char* get() const;

	private:
		void set(const char* value);
		void render() override;

	private:
		std::vector<const char*> allowed_values_{};
		int index_ = 0;
	};
}
