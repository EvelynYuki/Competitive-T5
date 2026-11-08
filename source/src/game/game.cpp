#include <std_include.hpp>

#include "game.hpp"

#include <utils/finally.hpp>

namespace game
{
	std::string get_dvar_string(const char* name)
	{
		const auto* dvar = game::funcs::Dvar_FindVar(name);
		if (!dvar)
		{
			return {};
		}

		return dvar->current.string;
	}

	bool get_dvar_bool(const char* name)
	{
		const auto* dvar = game::funcs::Dvar_FindVar(name);
		if (!dvar)
		{
			return false;
		}

		return dvar->current.enabled;
	}

	int get_dvar_int(const char* name)
	{
		const auto* dvar = game::funcs::Dvar_FindVar(name);
		if (!dvar)
		{
			return 0;
		}

		return dvar->current.integer;
	}

	float get_dvar_float(const char* name)
	{
		const auto* dvar = game::funcs::Dvar_FindVar(name);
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

	bool in_strat_tester()
	{
		const auto fs_game = get_dvar_string("fs_game");
		return fs_game == "mods/Strat Tester";
	}

	bool compare_colors(color_t a, color_t b)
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
		if (!game::vars::gScrVarGlob)
		{
			return 0;
		}

		const auto glob = *game::vars::gScrVarGlob;
		if (!glob)
		{
			return 0;
		}

		int free = 0;
		for (int i = 0; i < MAX_VARIABLES; ++i)
		{
			const auto variable = glob->childVariables[i];
			const auto status = static_cast<structs::VarStat>(variable.w.bits.status);

			if (status == structs::VarStat::FREE)
			{
				++free;
			}
		}

		return free;
	}

	int get_pluto_version()
	{
		const auto shortver = get_dvar_string("shortversion");
		const auto version = shortver.substr(1);
		return std::stoi(version);
	}

	std::string get_map_name()
	{
		return get_dvar_string("mapname");
	}

	gameType_t get_game_type()
	{
		if (get_dvar_bool("spmode"))
		{
			return gameType_t::GAMETYPE_SP;
		}
		else if (get_map_name() == "zombietron")
		{
			return gameType_t::GAMETYPE_ZT;
		}
		else if (get_dvar_bool("zombiemode"))
		{
			return gameType_t::GAMETYPE_ZM;
		}
		else if (get_map_name() == "frontend")
		{
			return gameType_t::GAMETYPE_FRONTEND;
		}

		return gameType_t::GAMETYPE_UNKNOWN;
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
