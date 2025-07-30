#include <fstream>
#include <sstream>
#include <vector>

#include "hash.hpp"

namespace utils::hash
{
	namespace
	{
		static std::string to_hex(uint32_t data) {
			char buffer[9];
			snprintf(buffer, sizeof(buffer), "%08X", data);
			return std::string(buffer);
		}
	}

	std::string hash_buffer(const uint8_t* data, size_t length)
	{
		static uint32_t lookup_table[256] = {};

		// generate the look up table
		if (!lookup_table[1])
		{
			for (uint32_t byte = 0; byte < 256; ++byte)
			{
				uint32_t crc = byte;
				for (int j = 0; j < 8; ++j)
				{
					crc = (crc & 1) ? 0xEDB88320U ^ (crc >> 1) : crc >> 1;
				}

				lookup_table[byte] = crc;
			}
		}

		// calculate the checksum
		uint32_t crc = 0xFFFFFFFF;
		while (length--)
		{
			crc = lookup_table[(crc ^ *data++) & 0xFF] ^ (crc >> 8);
		}

		// returned hexed version
		return "0x" + to_hex(~crc);
	}

	// direct string for convenience purposes
	std::string hash_string(std::string data)
	{
		const uint8_t* bytes = reinterpret_cast<const uint8_t*>(data.data());
		return hash_buffer(bytes, data.size());
	}

	std::string hash_file(std::string file_path)
	{
		// attempt to open the file
		std::ifstream file(file_path, std::ios::binary);

		// looks like we failed to open the file
		if (!file.is_open())
		{
			return "0x00000000";
		}

		// return the hash based on the file data
		std::vector<uint8_t> buffer(std::istreambuf_iterator<char>(file), {});
		return hash_buffer(buffer.data(), buffer.size());
	}
}