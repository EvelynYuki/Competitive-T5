#pragma once

namespace renderer
{
	void run();
	void add(const std::function<void()>& callback);
}