#pragma once

namespace temp_scheduler
{
	enum pipeline
	{
		// Asynchronuous pipeline, disconnected from the game
		async = 0,

		// The game's rendering pipeline
		renderer,

		// The game's main thread
		main,

		count
	};

	static constexpr bool cond_continue = false;
	static constexpr bool cond_end = true;

	void execute(pipeline type);

	void schedule(const std::function<bool()>& callback, pipeline type,
		std::chrono::milliseconds delay = std::chrono::milliseconds(0)
	);
	
	void loop(const std::function<void()>& callback, pipeline type,
		std::chrono::milliseconds delay = std::chrono::milliseconds(0)
	);
	
	void once(const std::function<void()>& callback, pipeline type,
		std::chrono::milliseconds delay = std::chrono::milliseconds(0)
	);
}