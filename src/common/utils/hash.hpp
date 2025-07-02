#pragma once

#include <string>

namespace utils::hash
{
	std::string hash_buffer(void* data, uint32_t size);
	std::string hash_string(std::string data);
	std::string hash_file(std::string file_path);
	template<typename T>
	std::string hash_any(T t, uint32_t size);
}