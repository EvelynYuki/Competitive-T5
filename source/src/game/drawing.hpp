#pragma once

namespace game::drawing
{
	using namespace structs;

	struct rgba_sector_t
	{
		float r, g, b, a;
	};

	struct rgb_sector_t
	{
		float r, g, b;
	};

	enum text_style_t
	{
		TEXT_STYLE_NONE = 0,
		TEXT_STYLE_SHADOW_NORMAL = 3,
		TEXT_STYLE_SHADOW_THICK = 6,
		// 128 exists, but no noticable difference to 0
	};

	int R_TextHeight(const Font_s* font);
	void text(const char* text, Font_s* font, float x, float y, float scale, const float color[4], bool shadow, bool centered = false, float rotation = 0.0f, text_style_t style = TEXT_STYLE_NONE);
	float debug_line(const std::string& text, float y);

	rgba_sector_t get_rainbow_color(const float alpha = 1.0f);
}
