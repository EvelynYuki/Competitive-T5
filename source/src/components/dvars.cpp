#include <std_include.hpp>

#ifndef CT5_LITE
#include "dvars.hpp"
#include "threader.hpp"

namespace dvars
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

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			threader::add(sync_dvars);
		}

		component_priority priority() const override
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(dvars::component)
#endif
