#pragma once

#include <string>

namespace utils::hash
{
	std::string HashBuffer(void* data, uint32_t size);
	std::string HashString(std::string data);
	std::string hash_file(std::string file_path);
	template<typename T>
	std::string HashAny(T t, uint32_t size);
}