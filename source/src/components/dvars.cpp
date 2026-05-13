#include <std_include.hpp>

#include "dvars.hpp"
#include "callbacks.hpp"

namespace components::dvars
{
	std::vector<sync_entry_t> sync_entries;

	namespace
	{
		void sync_dvars()
		{
			try
			{
				for (auto& entry : sync_entries)
				{
					entry.apply();
				}
			}
			catch (const std::exception& e)
			{
				LOG_ERROR("Dvar Sync Error: {}", e.what());
			}
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			callbacks::on_frame(sync_dvars);
		}
	};
}

REGISTER_COMPONENT(components::dvars::component)
