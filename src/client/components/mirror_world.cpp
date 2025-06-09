#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "scheduler.hpp"

namespace mirror_world
{
	namespace
	{

	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{

		}
	};
}

REGISTER_COMPONENT(mirror_world::component)