#include <std_include.hpp>

#ifndef CT5_LITE

#include "dvar_sync.hpp"
#include "threader.hpp"

namespace dvar_sync
{
	std::vector<sync_entry_t> sync_entries;

	namespace
	{
		void sync_dvars()
		{
			for (auto& entry : sync_entries)
			{
				entry.apply();
			}
		}
	}

	void init()
	{
		threader::add(sync_dvars);
	}
}

#endif
