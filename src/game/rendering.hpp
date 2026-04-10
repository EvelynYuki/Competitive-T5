#pragma once

namespace game::rendering
{
	extern Font_s* smallDevFont;
	extern Font_s* bigDevFont;
	extern Font_s* consoleFont;
	extern Font_s* bigFont;
	extern Font_s* smallFont;
	extern Font_s* boldFont;
	extern Font_s* normalFont;
	extern Font_s* extraBigFont;

	struct rgba_sector_t
	{
		float r, g, b, a;
	};

	struct rgb_sector_t
	{
		float r, g, b;
	};

	void setup_fonts();
	int R_TextHeight(const Font_s* font);
	const char* label(const char* label, const char* text);
	void text(const char* text, Font_s* font, float x, float y, float scale, const float color[4], bool shadow, bool centered = false, float rotation = 0.0f);
	float debug_line(const std::string& text, float y);

	rgba_sector_t get_rainbow_color(const float alpha = 1.0f);
}
