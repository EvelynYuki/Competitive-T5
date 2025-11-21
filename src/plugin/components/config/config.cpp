#include <std_include.hpp>

#include <loader/component_loader.hpp>

namespace config
{
	namespace
	{
		void load_config()
		{

		}

		void save_config()
		{
			
		}
	}

	class component final : public generic_component
	{
	public:
		void on_startup() override
		{
			// init settings
			load_config();
			// init overlay

			// on overlay close, call save
		}
	};
}

REGISTER_COMPONENT(config::component)
