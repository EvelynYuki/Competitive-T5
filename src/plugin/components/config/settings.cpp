#include <std_include.hpp>

#include "settings.hpp"

namespace settings
{
	game::Font_s* get_font_from_dvar(const game::dvar_s* dvar)
	{
		const int font = dvar->current.integer;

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
