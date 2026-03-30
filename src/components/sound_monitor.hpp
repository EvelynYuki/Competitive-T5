#pragma once

#ifndef CT5_LITE

namespace sound_monitor
{
	using callback_t = std::function<bool(game::SndStartAliasInfo*)>;
	void listen(const std::string& sound_name, callback_t callback);
	void listen_prefix(const std::string& prefix, callback_t callback);
}

#endif
