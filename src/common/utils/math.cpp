#include "math.hpp"

#include <chrono>

namespace utils::math {
	__int64 current_timestamp()
	{
		auto now = std::chrono::system_clock::now();
		auto epoch_time = std::chrono::time_point_cast<std::chrono::seconds>(now).time_since_epoch();
		return epoch_time.count();
	}
}