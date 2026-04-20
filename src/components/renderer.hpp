#pragma once

#ifndef CT5_LITE
namespace renderer
{
	using callback_t = std::function<void()>;
	void add(callback_t callback);
}
#endif
