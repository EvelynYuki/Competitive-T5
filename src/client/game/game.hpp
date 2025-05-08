#pragma once

#include <utils/nt.hpp>

namespace game
{
	size_t get_base();
	DWORD get_header_checksum();
	bool is_sp();
	bool is_mp();
}