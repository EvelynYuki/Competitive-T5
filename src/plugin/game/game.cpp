#include <std_include.hpp>

#include "game.hpp"

#include <utils/string.hpp>
#include <utils/finally.hpp>

namespace game
{
	// TODO: move to settings.hpp
	Font_s* get_optional_font(const dvar_s* dvar)
	{
		const int font = dvar->current.integer;

		switch (font)
		{
		case  0:	return bigDevFont;
		case  1:	return smallDevFont;
		case  2:	return extraBigFont;
		case  3:	return bigFont;
		case  4:	return boldFont;
		case  5:	return normalFont;
		case  6:	return smallFont;
		default:	return normalFont;
		}
	}

	// because the original crashes if font is nullptr
	// TODO: move to ui util
	int R_TextHeight(const Font_s* font)
	{
		if (!font)
		{
			return 0;
		}
		return font->pixelHeight;
	}

	// TODO: move to ui util
	const char* label_text(const char* label, const char* text)
	{
		static char buffer[512];
		snprintf(buffer, sizeof(buffer), "%s: %s", label, text);
		return buffer;
	}

	// TODO: move to ui util
	void draw_text(const char* text, Font_s* font, float x, float y, float scale, const float color[4], bool shadow)
	{
		const auto max_chars = std::strlen(text);

		if (shadow)
		{
			constexpr float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.2f };
			R_AddCmdDrawText(text, max_chars, font, x + 1, y + 1, scale, scale, 0.0f, shadow_color, 0);
		}

		R_AddCmdDrawText(text, max_chars, font, x, y, scale, scale, 0.0f, color, 0);
	}

	// TODO: move to settings.hpp
	std::string get_dvar_type_str(dvarType_t type)
	{
		std::string type_str{};

		switch (type)
		{
		case game::DVAR_TYPE_BOOL:              type_str = "DVAR_TYPE_BOOL";				break;
		case game::DVAR_TYPE_FLOAT:             type_str = "DVAR_TYPE_FLOAT";				break;
		case game::DVAR_TYPE_FLOAT_2:           type_str = "DVAR_TYPE_FLOAT_2";				break;
		case game::DVAR_TYPE_FLOAT_3:           type_str = "DVAR_TYPE_FLOAT_3";				break;
		case game::DVAR_TYPE_FLOAT_4:           type_str = "DVAR_TYPE_FLOAT_4";				break;
		case game::DVAR_TYPE_INT:               type_str = "DVAR_TYPE_INT";					break;
		case game::DVAR_TYPE_ENUM:              type_str = "DVAR_TYPE_ENUM";				break;
		case game::DVAR_TYPE_STRING:            type_str = "DVAR_TYPE_STRING";				break;
		case game::DVAR_TYPE_COLOR:             type_str = "DVAR_TYPE_COLOR";				break;
		case game::DVAR_TYPE_INT64:             type_str = "DVAR_TYPE_INT64";				break;
		case game::DVAR_TYPE_LINEAR_COLOR_RGB:  type_str = "DVAR_TYPE_LINEAR_COLOR_RGB";	break;
		case game::DVAR_TYPE_COLOR_XYZ:         type_str = "DVAR_TYPE_COLOR_XYZ";			break;
		case game::DVAR_TYPE_COUNT:             type_str = "DVAR_TYPE_COUNT";				break;
		default:                                type_str = "UNKNOWN_DVAR_TYPE";				break;
		}

		return type_str;
	}

	std::string get_map_name()
	{
		const auto* map_name = game::Dvar_GetString("mapname");

		if (!map_name)
		{
			return "";
		}

		return map_name;
	}

	bool is_paused()
	{
		return game::Dvar_GetInt("cl_paused") == 1;
	}

	bool is_multiplayer()
	{
		return *reinterpret_cast<int*>(0x401337) == 0x281488C0;
	}
}
