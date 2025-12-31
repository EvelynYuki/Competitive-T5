#pragma once

namespace sound_monitor
{
	using callback_t = std::function<bool(game::SndStartAliasInfo*)>;
	void listen(const std::string& sound_name, callback_t callback);
}
