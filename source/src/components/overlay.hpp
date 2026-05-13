#pragma once

namespace components::overlay
{
	extern bool open;
	extern bool set_overlay_pos;
	extern settings::Category* current_category;

	void render();
}
