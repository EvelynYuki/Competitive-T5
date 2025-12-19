#include <std_include.hpp>

#include "game.hpp"

#include <utils/string.hpp>
#include <utils/finally.hpp>

namespace game
{
	std::string get_map_name()
	{
		const auto* map_name = game::Dvar_GetString("mapname");

		if (!map_name)
		{
			return "";
		}

		return map_name;
	}

	bool is_paused()
	{
		return game::Dvar_GetInt("cl_paused") == 1;
	}

	bool is_multiplayer()
	{
		return *reinterpret_cast<int*>(0x401337) == 0x281488C0;
	}

	void set_mouse_control(bool state)
	{
		static auto in_mouse = reinterpret_cast<int**>(0x0276C098);
		static auto b_in_mouse = reinterpret_cast<bool*>(0x0276C0C1);

		*(*in_mouse + 0x18) = state;
		*b_in_mouse = state;
	}
}
