#include <std_include.hpp>

#include <loader/component_loader.hpp>

namespace config
{
	namespace
	{
		void load()
		{

		}

		void save()
		{
			
		}
	}

	class component final : public generic_component
	{
	public:
		void on_startup() override
		{
			// init settings
			load();

			// init overlay

			// on overlay close, call save
		}
	};
}

REGISTER_COMPONENT(config::component)
