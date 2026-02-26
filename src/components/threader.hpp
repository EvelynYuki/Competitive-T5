#pragma once

namespace threader
{
	using callback_t = std::function<void()>;
	void add(callback_t callback);
}
