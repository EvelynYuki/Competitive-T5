#pragma once

#include <utils/nt.hpp>
#include <game/symbols.hpp>

namespace game
{
// for adding commands with ease
#define Cmd_AddCommand(name, func) \
	static game::cmd_function_s name##_cmd_f{}; \
	game::Cmd_AddCommandInternal(#name, func, &name##_cmd_f);

	std::string get_map_name();
	bool is_paused();
	bool is_multiplayer();

	void set_mouse_control(bool state);
}
