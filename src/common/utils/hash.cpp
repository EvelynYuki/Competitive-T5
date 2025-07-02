#include "hash.hpp"
#include <memory>
#include "blake3.h"
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <iomanip>

namespace utils::hash
{
	std::string hash_buffer(void* data, uint32_t size)
	{
		blake3_hasher hasher;
		blake3_hasher_init(&hasher);

		unsigned char buff[8192];
		if (!(size <= 8192))
		{
			return "";
		}

		memcpy(&buff, data, size);
		blake3_hasher_update(&hasher, &buff, size);
		uint8_t output[BLAKE3_OUT_LEN];
		blake3_hasher_finalize(&hasher, output, BLAKE3_OUT_LEN);

		std::ostringstream hash;
		for (size_t i = 0; i < BLAKE3_OUT_LEN; ++i)
		{
			hash << std::hex << std::setw(2) << std::setfill('0') << (int)output[i];
		}

		return hash.str();
	}

	std::string hash_string(std::string data)
	{
		blake3_hasher hasher;
		blake3_hasher_init(&hasher);

		blake3_hasher_update(&hasher, data.c_str(), data.length());
		uint8_t output[BLAKE3_OUT_LEN];
		blake3_hasher_finalize(&hasher, output, BLAKE3_OUT_LEN);

		std::ostringstream hash;
		for (size_t i = 0; i < BLAKE3_OUT_LEN; ++i)
		{
			hash << std::hex << std::setw(2) << std::setfill('0') << (int)output[i];
		}

		return hash.str();
	}

	std::string hash_file(std::string file_path)
	{
		std::ifstream file_stream(file_path, std::ios::binary);
		if (!file_stream.is_open())
		{
			return "";
		}

		blake3_hasher hasher;
		blake3_hasher_init(&hasher);

		std::vector<char> buffer(8192);
		while (file_stream.good())
		{
			file_stream.read(buffer.data(), buffer.size());
			std::streamsize bytes_read = file_stream.gcount();
			if (bytes_read > 0)
			{
				blake3_hasher_update(&hasher, buffer.data(), static_cast<size_t>(bytes_read));
			}
		}

		uint8_t output[BLAKE3_OUT_LEN];
		blake3_hasher_finalize(&hasher, output, BLAKE3_OUT_LEN);

		std::ostringstream hash;
		for (size_t i = 0; i < BLAKE3_OUT_LEN; ++i)
		{
			hash << std::hex << std::setw(2) << std::setfill('0') << (int)output[i];
		}

		return hash.str();
	}

	template<typename T>
	std::string hash_any(T t, uint32_t size)
	{
		blake3_hasher hasher;
		blake3_hasher_init(&hasher);

		unsigned char buff[8192];
		if (!(size <= 8192))
		{
			return "";
		}

		memcpy(&buff, t, size);
		blake3_hasher_update(&hasher, &buff, size);
		uint8_t output[BLAKE3_OUT_LEN];
		blake3_hasher_finalize(&hasher, output, BLAKE3_OUT_LEN);

		std::ostringstream hash;
		for (size_t i = 0; i < BLAKE3_OUT_LEN; ++i)
		{
			hash << std::hex << std::setw(2) << std::setfill('0') << (int)output[i];
		}

		return hash.str();
	}
}
