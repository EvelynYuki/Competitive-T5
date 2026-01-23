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

	virtual void on_game_init() {}
	virtual void on_game_shutdown() {}

	virtual void on_round_start() {}
	virtual void on_round_end() {}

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
