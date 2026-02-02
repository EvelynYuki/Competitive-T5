#pragma once

#include <utils/nt.hpp>
#include <game/symbols.hpp>

namespace game
{
// for adding commands with ease
#define Cmd_AddCommand(name, func) \
	static game::cmd_function_s name##_cmd_f{}; \
	game::Cmd_AddCommandInternal(#name, func, &name##_cmd_f);

	std::string get_dvar_string(const char* name);
	bool get_dvar_bool(const char* name);
	int get_dvar_int(const char* name);
	float get_dvar_float(const char* name);

	bool is_paused();
	bool is_coop();
	bool is_multiplayer();
	bool is_zombies_map();
}
