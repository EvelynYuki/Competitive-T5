#pragma once

namespace utils::timer
{
	class Timer
	{
	public:
		Timer()
			:
			running_(false),
			paused_(false),
			countdown_(false),
			accumulated_(0),
			remaining_(0ms),
			last_now_(std::chrono::steady_clock::now())
		{
		}

		void start();
		void pause();
		void resume();
		void reset();
		void stop();

		void set_countdown(bool enabled);
		void set_remaining(std::chrono::milliseconds time);
		void set_elapsed(std::chrono::milliseconds ms);

		bool is_paused() const;
		bool is_countdown() const;

		std::chrono::milliseconds elapsed() const;
		std::chrono::milliseconds remaining() const;

		static std::string format(std::chrono::milliseconds ms, bool with_ms = true);

	private:
		bool running_;
		bool paused_;
		bool countdown_;

		mutable std::chrono::steady_clock::time_point last_now_;
		std::chrono::steady_clock::time_point start_point_;
		std::chrono::milliseconds remaining_;

	public:
		mutable std::chrono::steady_clock::duration accumulated_;
	};
}
