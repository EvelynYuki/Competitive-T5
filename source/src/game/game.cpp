#include <std_include.hpp>

#include "game.hpp"

#include <utils/finally.hpp>

namespace game
{
	std::string get_dvar_string(const char* name)
	{
		const auto* dvar = Dvar_FindVar(name);
		if (!dvar)
		{
			return {};
		}

		return dvar->current.string;
	}

	bool get_dvar_bool(const char* name)
	{
		const auto* dvar = Dvar_FindVar(name);
		if (!dvar)
		{
			return false;
		}

		return dvar->current.enabled;
	}

	int get_dvar_int(const char* name)
	{
		const auto* dvar = Dvar_FindVar(name);
		if (!dvar)
		{
			return 0;
		}

		return dvar->current.integer;
	}

	float get_dvar_float(const char* name)
	{
		const auto* dvar = Dvar_FindVar(name);
		if (!dvar)
		{
			return 0.0f;
		}

		return dvar->current.value;
	}

	bool is_ingame()
	{
		return get_dvar_bool("cl_ingame");
	}

	bool is_paused()
	{
		return get_dvar_int("cl_paused") == 1;
	}

	bool is_coop()
	{
		if (get_map_name() == "frontend")
		{
			return false;
		}

		return get_dvar_bool("onlinegame");
	}

	bool is_coop_and_hosting()
	{
		return get_dvar_bool("onlinegameandhost");
	}

	bool is_non_host()
	{
		return is_coop() && !is_coop_and_hosting();
	}

	bool is_multiplayer()
	{
		return *reinterpret_cast<int*>(0x401337) == 0x281488C0;
	}

	std::string get_map_name()
	{
		return get_dvar_string("mapname");
	}

	bool in_zombies_map()
	{
		const auto mapname = get_map_name();
		const auto ingame = game::is_ingame();
		return utils::string::starts_with(mapname, "zombie_") && ingame;
	}

	bool in_main_menu()
	{
		const auto mapname = get_map_name();
		return mapname == "frontend";
	}

	bool in_strat_tester()
	{
		const auto fs_game = game::get_dvar_string("fs_game");
		return fs_game == "mods/Strat Tester";
	}

	bool org_cmp(const vec3_t& a, const vec3_t& b)
	{
		return a.x == b.x
			&& a.y == b.y
			&& a.z == b.z;
	}

	bool compare_colors(game::color_t a, game::color_t b)
	{
		return a.r == b.r
			&& a.g == b.g
			&& a.b == b.b
			&& a.a == b.a;
	}

	void show_error(const std::string& message)
	{
		MessageBoxA(nullptr, message.c_str(), "Competitive T5", MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
		ExitProcess(0);
	}

	int get_free_variables()
	{
		if (!gScrVarGlob)
		{
			return 0;
		}

		const auto glob = *gScrVarGlob;
		if (!glob)
		{
			return 0;
		}

		int free = 0;
		for (int i = 0; i < MAX_VARIABLES; ++i)
		{
			const auto variable = glob->childVariables[i];
			const auto status = static_cast<VarStat>(variable.w.bits.status);

			if (status == VarStat::FREE)
			{
				++free;
			}
		}

		return free;
	}

	int get_pluto_version()
	{
		const auto shortver = game::get_dvar_string("shortversion");
		const auto version = shortver.substr(1);
		return std::stoi(version);
	}

	std::filesystem::path get_pluto_path()
	{
		static utils::nt::library self{};
		return self.get_folder().parent_path();
	}

	std::filesystem::path get_plugin_path()
	{
		static auto self = utils::nt::library::get_by_address(get_plugin_path);
		return self.get_path();
	}
}
