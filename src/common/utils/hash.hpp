#pragma once

#include <string>

namespace utils::hash
{
	std::string hash_buffer(const uint8_t* data, size_t length);
	std::string hash_string(std::string data);
	std::string hash_file(std::string file_path);
}