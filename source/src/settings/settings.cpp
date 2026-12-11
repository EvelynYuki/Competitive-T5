#include <std_include.hpp>

#include "settings.hpp"

namespace settings
{
	static std::vector<Category*> categories_{};

	void register_category(Category* category)
	{
		if (category->get_name().empty())
		{
			throw std::exception("Category name can not be empty.");
		}

		LOG_INFO("Registering category \"{}\"", category->get_name());
		categories_.emplace_back(category);
	}

	void register_setting(Setting* setting, Category* category)
	{
		if (setting->get_name().empty())
		{
			throw std::exception("Setting name can not be empty.");
		}

		LOG_INFO("Registering setting \"{}\" into category \"{}\"", setting->get_name(), category->get_name());
		category->add_setting(setting);
	}

	std::vector<Category*> get_categories()
	{
		return categories_;
	}

	game::structs::Font_s* get_font(const char* value)
	{
		static std::unordered_map<std::string, game::structs::Font_s*> font_names = {
			{ "Debug (Large)",	game::drawing::bigDevFont },
			{ "Debug (Small)",	game::drawing::smallDevFont },
			{ "Console",		game::drawing::consoleFont },
			{ "Extra Large",	game::drawing::extraBigFont },
			{ "Large",			game::drawing::bigFont },
			{ "Bold",			game::drawing::boldFont },
			{ "Normal",			game::drawing::normalFont },
			{ "Small",			game::drawing::smallFont }
		};

		// only return the font if it has it
		auto it = font_names.find(value);
		if (it != font_names.end())
		{
			return it->second;
		}

		// default to normal
		return game::drawing::normalFont;
	}
}
