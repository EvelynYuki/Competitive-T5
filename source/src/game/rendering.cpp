#include <std_include.hpp>

#include "rendering.hpp"

#define RAINBOW_SPEED 0.15f

namespace game::rendering
{
	Font_s* smallDevFont;
	Font_s* bigDevFont;
	Font_s* consoleFont;
	Font_s* bigFont;
	Font_s* smallFont;
	Font_s* boldFont;
	Font_s* normalFont;
	Font_s* extraBigFont;

	namespace
	{
		static rgb_sector_t hue_sector_to_rgb(float hue, float intensity, float secondary)
		{
			if (hue < 60.0f)
			{
				return { intensity, secondary, 0.0f };
			}

			if (hue < 120.0f)
			{
				return { secondary, intensity, 0.0f };
			}

			if (hue < 180.0f)
			{
				return { 0.0f, intensity, secondary };
			}

			if (hue < 240.0f)
			{
				return { 0.0f, secondary, intensity };
			}

			if (hue < 300.0f)
			{
				return { secondary, 0.0f, intensity };
			}

			return { intensity, 0.0f, secondary };
		}

		rgba_sector_t hsv_to_rgb(float hue, float saturation, float value, float alpha = 1.0f)
		{
			const float intensity = value * saturation;
			const float hue_sector = hue / 60.0f;
			const float hue_sector_offset = std::fabsf(std::fmodf(hue_sector, 2.0f) - 1.0f);

			const float secondary = intensity * (1.0f - hue_sector_offset);
			const float match = value - intensity;
			const rgb_sector_t color = hue_sector_to_rgb(hue, intensity, secondary);

			return
			{
				color.r + match,
				color.g + match,
				color.b + match,
				alpha
			};
		}
	}

	void setup_fonts()
	{
		smallDevFont	= game::funcs::R_RegisterFont("fonts/smallDevFont",	1);
		bigDevFont		= game::funcs::R_RegisterFont("fonts/bigDevFont",	1);
		consoleFont		= game::funcs::R_RegisterFont("fonts/consoleFont",	1);
		bigFont			= game::funcs::R_RegisterFont("fonts/bigFont",		1);
		smallFont		= game::funcs::R_RegisterFont("fonts/smallFont",		1);
		boldFont		= game::funcs::R_RegisterFont("fonts/boldFont",		1);
		normalFont		= game::funcs::R_RegisterFont("fonts/normalFont",	1);
		extraBigFont	= game::funcs::R_RegisterFont("fonts/extraBigFont",	1);
	}

	int R_TextHeight(const Font_s* font)
	{
		if (!font)
		{
			return 0;
		}

		return font->pixelHeight;
	}

	void text(const char* text, Font_s* font, float x, float y, float scale, const float color[4], bool shadow, bool centered, float rotation, text_style_t style)
	{
		const int max_chars = std::strlen(text);

		if (centered)
		{
			const auto screen_width = static_cast<float>(game::vars::vidConfig->displayWidth);
			const auto screen_height = static_cast<float>(game::vars::vidConfig->displayHeight);

			const auto text_width = game::funcs::R_TextWidth(text, 0, font) * scale;
			const auto text_height = R_TextHeight(font) * scale;

			const auto centered_x = (screen_width - text_width) / 2.0f + x;
			const auto centered_y = (screen_height - text_height) + y;

			x = centered_x;
			y = centered_y;
		}

		if (shadow)
		{
			const float base_shadow_offset = 1.0f;
			const float shadow_offset = base_shadow_offset * scale;
			constexpr float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.3f };
			game::funcs::R_AddCmdDrawText(text, max_chars, font, x + shadow_offset, y + shadow_offset, scale, scale, rotation, shadow_color, style);
		}

		game::funcs::R_AddCmdDrawText(text, max_chars, font, x, y, scale, scale, rotation, color, style);
	}

	float debug_line(const std::string& text, float y)
	{
		const auto scale = 0.75f;
		const auto line_spacing = 13.0f * scale;
		const float color[4] = { 1.0f, 1.0f, 1.0f, 0.9f };
		auto* scr_place_full = reinterpret_cast<ScreenPlacement*>(0xC78E18);

		// base the x off the screen placement and tracker x offset
		const auto x = scr_place_full->virtualViewableMax[0]
			- scr_place_full->virtualViewableMin[0]
			+ get_dvar_float("cg_debugInfoCornerOffset");

		game::funcs::CG_DrawDevString(scr_place_full, x, y, scale, scale, text.c_str(), color, 6, smallDevFont);
		return line_spacing;
	}

	rgba_sector_t get_rainbow_color(float alpha)
	{
		static uint64_t last_tick = GetTickCount64();
		uint64_t now = GetTickCount64();

		float delta = (now - last_tick) / 1000.0f;
		last_tick = now;

		const float speed = 360.0f * RAINBOW_SPEED;
		static float hue = 0.0f;

		hue = fmodf(hue + speed * delta, 360.0f);
		if (hue < 0.0f)
		{
			hue += 360.0f;
		}

		return hsv_to_rgb(hue, 0.75f, 1.0f, alpha);
	}
}
