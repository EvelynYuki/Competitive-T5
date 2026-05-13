#pragma once

#include "component_interface.hpp"

namespace component_loader
{
	using registration_functor = std::function<std::unique_ptr<component_interface>()>;
	void register_component(registration_functor functor);

	bool init();

	bool on_startup();
	void on_post_startup();
	void on_shutdown();

	void on_game_init([[maybe_unused]] int level_time, [[maybe_unused]] int restart);
	void on_game_shutdown([[maybe_unused]] int freeing_scripts);

	void on_round_start();
	void on_round_switch();
	void on_round_end();

	template <typename T>
	class installer final
	{
		static_assert(std::is_base_of_v<component_interface, T>, "component has invalid base class");

	public:
		installer()
		{
			register_component([]
			{
				return std::make_unique<T>();
			});
		}
	};
};

#define REGISTER_COMPONENT(name)                   \
namespace                                          \
{                                                  \
	component_loader::installer<name> __component; \
}
