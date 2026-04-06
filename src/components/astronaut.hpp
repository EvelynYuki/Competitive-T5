#pragma once

#ifndef CT5_LITE

namespace astronaut
{
	constexpr size_t MAX_NAME_LENGTH = 30;
	constexpr size_t ENTITY_SIZE = 844;
	constexpr uintptr_t ENTITY_BASE = 0x1A796F8;

	struct ent_t
	{
		std::byte pad0[320];
		uint32_t ai;
		std::byte pad1[ENTITY_SIZE - 324];
	};

	struct ai_t
	{
		std::byte pad0[80];
		char name[32];
	};
}

#endif
