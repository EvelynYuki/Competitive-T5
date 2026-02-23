#pragma once

namespace renderer
{
	using callback_t = std::function<void()>;
	void add(callback_t callback);
}
