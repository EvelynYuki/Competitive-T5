#pragma once

namespace sound_monitor
{
	using callback_t = std::function<void()>;
	void listen(const std::string& sound_name, callback_t callback);
}
