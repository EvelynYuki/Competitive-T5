#pragma once

namespace scheduler
{
	enum pipeline
	{
		// Asynchronuous pipeline, disconnected from the game
		async = 0,

		// The game's rendering pipeline
		renderer,

		// game's debug hud rendering pipeline
		debug_info_renderer,

		// when a map is loaded
		map_load,

		// The game's main thread
		main,

		count
	};

	static const bool cond_continue = false;
	static const bool cond_end = true;

	void execute(const pipeline type);

	void schedule(const std::function<bool()>& callback, pipeline type,
		std::chrono::milliseconds delay = std::chrono::milliseconds(0)
	);
	
	void loop(const std::function<void()>& callback, pipeline type,
		std::chrono::milliseconds delay = std::chrono::milliseconds(0)
	);
	
	void once(const std::function<void()>& callback, pipeline type,
		std::chrono::milliseconds delay = std::chrono::milliseconds(0)
	);
	
	void on_game_initialized(const std::function<void()>& callback, pipeline type,
		std::chrono::milliseconds delay = std::chrono::milliseconds(0)
	);
}