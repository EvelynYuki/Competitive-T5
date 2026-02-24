#include <std_include.hpp>

#include "dvar_sync.hpp"

namespace dvar_sync
{
	std::vector<sync_entry_t> sync_entries;

	namespace
	{
		scheduler::evaluation sync_dvars()
		{
			for (auto& entry : sync_entries)
			{
				entry.apply();
			}

			return scheduler::reschedule;
		}
	}

	void init()
	{
		plugin::get()->get_interface()->scheduler()->every(
			sync_dvars,
			50,
			scheduler::thread::game
		);
	}
}
