#pragma once

enum class component_priority
{
	min = 0,
	// must run after the steam_proxy
	name,
	// must run after the updater
	steam_proxy,
	updater,
	// must have the highest priority
	arxan,
};

enum class component_type
{
	client,
	server,
	any,
};

struct generic_component
{
	static constexpr auto type = component_type::any;

	virtual ~generic_component() = default;

	virtual void on_startup()
	{
	}

	virtual void on_shutdown()
	{
	}

	virtual void on_map_init()
	{
	}

	virtual void on_map_shutdown()
	{
	}

	virtual component_priority priority() const
	{
		return component_priority::min;
	}
};

struct client_component : generic_component
{
	static constexpr auto type = component_type::client;
};