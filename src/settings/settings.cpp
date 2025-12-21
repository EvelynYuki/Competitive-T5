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
		if (setting->get_name().empty())
		{
			throw std::exception("Setting name can not be empty.");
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
		const auto* value = dvar_->current.string;

		static std::map<const char*, game::Font_s*> font_names = {
			{ "Debug (Large)", game::bigDevFont },
			{ "Debug (Small)", game::smallDevFont },
			{ "Extra Large", game::extraBigFont },
			{ "Large", game::bigFont },
			{ "Bold", game::boldFont },
			{ "Default", game::normalFont },
			{ "Small", game::smallFont }
		};

		// only return the font if it has it
		if (font_names.contains(value))
		{
			return font_names.at(value);
		}

		// default to normal
		return game::normalFont;
	}
}
