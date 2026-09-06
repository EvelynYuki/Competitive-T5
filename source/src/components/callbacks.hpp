#pragma once

namespace components::callbacks
{
	using callback_t = std::function<void()>;
	using snd_callback_t = std::function<bool(game::structs::SndStartAliasInfo*)>;

	void on_frame(callback_t callback);
	void on_render(callback_t callback);
	void on_sound(const std::string& sound_name, snd_callback_t callback);
	void on_sound_prefix(const std::string& prefix, snd_callback_t callback);
	void on_gsc_notify(const std::string& name, callback_t callback);
	void on_gsc_notifies(const std::vector<std::string>& names, callback_t callback);
}
