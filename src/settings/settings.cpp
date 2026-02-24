#include <std_include.hpp>

#include "settings.hpp"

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
		plugin::get()->get_interface()->logging()->info(register_msg);
#endif

		categories_.emplace_back(category);
	}

	void register_setting(Setting* setting, Category* category)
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
		plugin::get()->get_interface()->logging()->info(register_msg);
#endif

		category->add_setting(setting);
	}

	std::vector<Category*> get_categories()
	{
		return categories_;
	}

	game::Font_s* get_font(const char* value)
	{
		static std::unordered_map<std::string, game::Font_s*> font_names = {
			{ "Debug (Large)",	game::rendering::bigDevFont },
			{ "Debug (Small)",	game::rendering::smallDevFont },
			{ "Console",		game::rendering::consoleFont },
			{ "Extra Large",	game::rendering::extraBigFont },
			{ "Large",			game::rendering::bigFont },
			{ "Bold",			game::rendering::boldFont },
			{ "Normal",			game::rendering::normalFont },
			{ "Small",			game::rendering::smallFont }
		};

		// only return the font if it has it
		auto it = font_names.find(value);
		if (it != font_names.end())
		{
			return it->second;
		}

		// default to normal
		return game::rendering::normalFont;
	}
}
