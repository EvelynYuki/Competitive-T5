#pragma once

#include <utils/nt.hpp>
#include <game/symbols.hpp>

namespace game
{
	Font_s* get_optional_font(const dvar_s* dvar);
	int R_TextHeight(const Font_s* font);
	const char* label_text(const char* label, const char* text);
	void draw_text(const char* text, Font_s* font, float x, float y, float scale, const float color[4], bool shadow);

	std::string get_dvar_type_str(dvarType_t type);

	std::string get_map_name();
	bool is_paused();
	bool is_multiplayer();
}
