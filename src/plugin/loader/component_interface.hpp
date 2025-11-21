#pragma once

enum class component_priority
{
	low = 0,
	normal,
	high
};

struct generic_component
{
	virtual ~generic_component() = default;

	virtual void on_startup()
	{
	}

	virtual void on_shutdown()
	{
	}

	virtual component_priority priority() const
	{
		return component_priority::normal;
	}
};
