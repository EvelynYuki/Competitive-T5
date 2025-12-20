#include <std_include.hpp>

#include "settings.hpp"
#include "types/toggle.hpp"

#include <utils/string.hpp>

namespace settings
{
	static std::vector<Category*> categories_{};

	void register_category(Category* category)
	{
		if (category->get_name().empty())
		{
			throw std::exception("Category name can not be empty.");
		}

#ifdef CT5_DEBUG
		const auto register_msg = std::format("Registering category \"{}\"", category->get_name());
		plugin::pluto()->logging()->info(register_msg);
#endif

		categories_.emplace_back(category);
	}

	void register_setting(Category* category, Setting* setting)
	{
		if (setting->get_name().empty() || setting->get_description().empty())
		{
			throw std::exception("Setting name or description can not be empty.");
		}

#ifdef CT5_DEBUG
		const auto register_msg = std::format(
			"Registering setting \"{}\" into category \"{}\"",
			setting->get_name(),
			category->get_name()
		);
		plugin::pluto()->logging()->info(register_msg);
#endif

		category->add_setting(setting);
	}

	std::vector<Category*> get_categories()
	{
		return categories_;
	}

	game::Font_s* get_font_from_dvar(const game::dvar_s* dvar_)
	{
		const int font = dvar_->current.integer;

		switch (font)
		{
		case  0:	return game::bigDevFont;
		case  1:	return game::smallDevFont;
		case  2:	return game::extraBigFont;
		case  3:	return game::bigFont;
		case  4:	return game::boldFont;
		case  5:	return game::normalFont;
		case  6:	return game::smallFont;
		default:	return game::normalFont;
		}
	}
}
