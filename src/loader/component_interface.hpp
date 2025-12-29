#pragma once

enum class component_priority
{
	low = 0,
	normal,
	high
};

struct component_interface
{
	virtual ~component_interface() = default;

	virtual void on_startup() {}
	virtual void on_shutdown() {}
	virtual void on_game_init([[maybe_unused]] int level_time, [[maybe_unused]] int restart) {}
	virtual void on_game_shutdown([[maybe_unused]] int freeing_scripts) {}

	virtual component_priority priority() const
	{
		return component_priority::normal;
	}

#ifdef CT5_DEBUG
	virtual std::string get_name() const
	{
		const std::string name = typeid(*this).name();
		return name;
	}
#endif
};
