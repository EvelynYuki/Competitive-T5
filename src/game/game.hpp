#pragma once

#include <utils/nt.hpp>
#include <game/symbols.hpp>

namespace game
{
	struct color_t
	{
		float r, g, b, a;
	};

	struct vec3_t
	{
		float x, y, z;
	};

	struct vec2_t
	{
		float x, y;
	};

// for adding commands with ease
#define Cmd_AddCommand(name, func) \
	static game::cmd_function_s name##_cmd_f{}; \
	game::Cmd_AddCommandInternal(#name, func, &name##_cmd_f);

	std::string get_dvar_string(const char* name);
	bool get_dvar_bool(const char* name);
	int get_dvar_int(const char* name);
	float get_dvar_float(const char* name);

	int get_pluto_version();

	bool is_paused();
	bool is_coop();
	bool is_multiplayer();
	bool is_zombies_map();
	bool is_strat_tester();

	bool org_cmp(const vec3_t& a, const vec3_t& b);
	bool compare_colors(color_t a, color_t b);
	std::filesystem::path get_pluto_path();
}
