#include <std_include.hpp>

#include "components/callbacks.hpp"

#include <utils/hook.hpp>

#ifdef STAGING_BUILD
namespace components::debugging::testing
{
	namespace
	{
		void test_cmd_f()
		{
			const auto args = game::command::args();
			if (args.size() == 0)
			{
				LOG_ERROR("USAGE: test <arg>");
				return;
			}

			LOG_INFO("Command: \"test {}\"", args.at(0));
		}

		void print_onlinegame_f()
		{
			const auto onlinegame = game::get_dvar_bool("onlinegame");
			const auto onlinegameandhost = game::get_dvar_bool("onlinegameandhost");

			LOG_INFO("\"onlinegame\" value: {}", onlinegame);
			LOG_INFO("\"onlinegameandhost\" value: {}", onlinegameandhost);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			game::command::add("test", test_cmd_f);
			game::command::add("print_onlinegame", print_onlinegame_f);
		}
	};
}

REGISTER_COMPONENT(components::debugging::testing::component)
#endif
