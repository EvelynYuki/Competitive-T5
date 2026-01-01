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

	void Timer::resume()
	{
		if (!this->running_ || !this->paused_)
		{
			return;
		}

		this->paused_ = false;
		this->start_point_ = std::chrono::steady_clock::now();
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
		auto total = this->accumulated_;

		// only increment the total if we're not paused
		// this should solve that issue we were getting with the round timer
		if (this->running_ && !this->paused_)
		{
			total += std::chrono::steady_clock::now() - this->start_point_;
		}

		return std::chrono::duration_cast<std::chrono::milliseconds>(total);
	}

	std::string Timer::format(std::chrono::milliseconds ms, bool with_ms) const
	{
		auto total_ms = ms.count();
		auto secs = total_ms / 1000;

		int hours = static_cast<int>(secs / 3600);
		int minutes = static_cast<int>((secs % 3600) / 60);
		int seconds = static_cast<int>(secs % 60);
		int millis = static_cast<int>(total_ms % 1000);
		char buffer[32];
		const auto size = sizeof(buffer);

		if (with_ms)
		{
			std::snprintf(buffer, size, "%02d:%02d:%02d.%02d", hours, minutes, seconds, millis);
		}
		else
		{
			std::snprintf(buffer, size, "%02d:%02d:%02d", hours, minutes, seconds);
		}

		return buffer;
	}
}
