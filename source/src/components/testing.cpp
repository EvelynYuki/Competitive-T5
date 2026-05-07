#include <std_include.hpp>

#ifdef DEBUG
namespace components::testing
{
	namespace
	{
		void test_cmd()
		{
			const auto args = game::command::args();
			if (args.size() == 0)
			{
				LOG_ERROR("USAGE: test <type>");
				return;
			}

			LOG_INFO("test = {}", args.at(0));
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			game::command::add("test", test_cmd);
		}
	};
}

REGISTER_COMPONENT(components::testing::component)
#endif
