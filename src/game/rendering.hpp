#pragma once

#include "structs.hpp"

namespace game::rendering
{
	struct rgba_sector_t
	{
		float r, g, b, a;
	};

	struct rgb_sector_t
	{
		float r, g, b;
	};

	int R_TextHeight(const Font_s* font);
	const char* label(const char* label, const char* text);
	void text(const char* text, Font_s* font, float x, float y, float scale, const float color[4], bool shadow, float rotation = 0.0f);

	rgba_sector_t get_rainbow_color(const float alpha = 1.0f);
}
