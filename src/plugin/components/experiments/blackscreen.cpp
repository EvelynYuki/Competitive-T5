#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>
#include "game/game.hpp"

#include <utils/hook.hpp>

#ifdef BLACK_SCREEN_EXPERIMENT

#include <timeapi.h>
#pragma comment(lib, "Winmm.lib")

namespace black_screen_experiment
{
	utils::hook::detour draw_frame_hook;

	namespace
	{
		DWORD sys_timeBase;
		bool sys_ms_initialized = false;

		// just completely override the function
		DWORD sys_milliseconds_hk()
		{
			if (!sys_ms_initialized)
			{
				sys_timeBase = timeGetTime();
				sys_ms_initialized = true;
			}

			const auto msec = timeGetTime() - sys_timeBase;
			game::Com_Printf(game::CON_CHANNEL_DONT_FILTER, "%d\n", msec);
			return msec;
		}
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			draw_frame_hook.create(0x62EF60, sys_milliseconds_hk);
		}
	};
}

REGISTER_COMPONENT(black_screen_experiment::component)

#endif