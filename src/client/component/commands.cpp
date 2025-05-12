#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "component/scheduler.hpp"

#include <utils/memory.hpp>

namespace commands
{
	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			//game::cmd_function_s* funcs = new game::cmd_function_s[1];
			//game::Cmd_AddCommandInternal("command_here", command_function_here, &funcs[0]);
		}
	};
}

REGISTER_COMPONENT(commands::component)