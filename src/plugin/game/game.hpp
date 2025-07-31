#pragma once

#include <utils/nt.hpp>
#include <game/symbols.hpp>

namespace game
{
	// drawing
	int R_TextHeight(const Font_s* font);

	const char* label_text(const char* text, const char* label);

	void draw_text(
		const char* text,
		Font_s* font,
		float x,
		float y,
		float scale,
		const float color[4],
		bool shadow
	);

	float draw_corner_text(float y, const char* text);

	Font_s* get_optional_font(const dvar_s* dvar);

	// internal game data
	int get_free_variables();
	int get_num_ents();
	int get_claymore_count();

	const char* get_blackscreen_estimate();
	const char* get_reset_estimate();

	std::string level_time_str();
	std::string level_time_ms_str();

	bool add_dvar_flags(dvar_s* dvar, int flags_to_add);
	bool remove_dvar_flags(dvar_s* dvar, int flags_to_remove);
	bool in_zombies_map();

	void set_mouse_control(bool state);
}