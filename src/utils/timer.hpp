#pragma once

namespace utils::timer
{
	class Timer
	{
	public:
		Timer() : running_(false), paused_(false), accumulated_(0)
		{
		}

		void start();
		void pause();
		void resume();
		void reset();
		void stop();

		bool is_paused() const;

		std::chrono::milliseconds elapsed() const;
		std::string format(std::chrono::milliseconds ms, bool with_ms = true) const;

	private:
		bool running_;
		bool paused_;
		std::chrono::steady_clock::time_point start_point_;
		std::chrono::steady_clock::duration accumulated_;
	};
}
