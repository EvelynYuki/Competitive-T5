#include <std_include.hpp>

#include "timer.hpp"

namespace utils::timer
{
	void Timer::start()
	{
		this->paused_ = false;
		this->running_ = true;
		this->accumulated_ = std::chrono::milliseconds::zero();
		this->start_point_ = std::chrono::steady_clock::now();
		this->last_now_ = this->start_point_;
	}

	void Timer::pause()
	{
		if (!this->running_ || this->paused_)
		{
			return;
		}

		this->accumulated_ += std::chrono::steady_clock::now() - this->start_point_;
		this->paused_ = true;
	}

	bool Timer::is_paused() const
	{
		return this->paused_;
	}

	void Timer::resume()
	{
		if (!this->running_ || !this->paused_)
		{
			return;
		}

		this->paused_ = false;
		this->start_point_ = std::chrono::steady_clock::now();
	}

	void Timer::reset()
	{
		this->accumulated_ = std::chrono::milliseconds::zero();
		this->start_point_ = std::chrono::steady_clock::now();
		this->last_now_ = this->start_point_;
	}

	void Timer::stop()
	{
		// cant stop when its not running idiot
		if (!this->running_)
		{
			return;
		}

		// do a final add up to get the correct time
		if (!this->paused_)
		{
			this->accumulated_ += std::chrono::steady_clock::now() - this->start_point_;
		}

		this->running_ = false;
		this->paused_ = false;
	}

	std::chrono::milliseconds Timer::elapsed() const
	{
		auto now = std::chrono::steady_clock::now();
		auto time_since = now - this->last_now_;
		auto effective_now = now;

		// hibernation causes a huge jump in time
		if (time_since > 5s)
		{
			effective_now = this->last_now_;
			this->start_point_ += (now - effective_now);
		}
		this->last_now_ = now;

		// only increment the total if we're not paused
		// this should solve that issue we were getting with the round timer
		auto total = this->accumulated_;
		if (this->running_ && !this->paused_)
		{
			total += effective_now - this->start_point_;
		}

		return std::chrono::duration_cast<std::chrono::milliseconds>(total);
	}

	std::string Timer::format(std::chrono::milliseconds ms, bool with_ms) const
	{
		const auto total_ms = ms.count();
		const auto total_secs = total_ms / 1000;

		const int hours = static_cast<int>(total_secs / 3600);
		const int minutes = static_cast<int>((total_secs % 3600) / 60);
		const int seconds = static_cast<int>(total_secs % 60);
		const int centis = static_cast<int>((total_ms % 1000) / 10); // 2 digits

		char buffer[32];

		if (hours > 0)
		{
			if (with_ms)
			{
				std::snprintf(buffer, sizeof(buffer), "%d:%02d:%02d.%02d", hours, minutes, seconds, centis);
			}
			else
			{
				std::snprintf(buffer, sizeof(buffer), "%d:%02d:%02d", hours, minutes, seconds);
			}
		}
		else if (minutes > 0)
		{
			if (with_ms)
			{
				std::snprintf(buffer, sizeof(buffer), "%d:%02d.%02d", minutes, seconds, centis);
			}
			else
			{
				std::snprintf(buffer, sizeof(buffer), "%d:%02d", minutes, seconds);
			}
		}
		else
		{
			if (with_ms)
			{
				std::snprintf(buffer, sizeof(buffer), "0:%02d.%02d", seconds, centis);
			}
			else
			{
				std::snprintf(buffer, sizeof(buffer), "0:%02d", seconds);
			}
		}

		return buffer;
	}

	void Timer::set_countdown(bool enabled)
	{
		this->countdown_ = enabled;
	}

	bool Timer::is_countdown() const
	{
		return this->countdown_;
	}

	void Timer::set_remaining(std::chrono::milliseconds time)
	{
		this->remaining_ = time;
		reset();
	}

	void Timer::set_elapsed(std::chrono::milliseconds ms)
	{
		this->accumulated_ = ms;
		this->start_point_ = std::chrono::steady_clock::now();
		this->last_now_ = this->start_point_;
		this->running_ = true;
		this->paused_ = false;
	}

	std::chrono::milliseconds Timer::remaining() const
	{
		if (!this->countdown_)
		{
			return 0ms;
		}

		const auto elapsed_time = elapsed();
		const auto remaining = this->remaining_ - elapsed_time;
		return std::max(remaining, 0ms);
	}
}
