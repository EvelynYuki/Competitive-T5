#pragma once

#ifndef CT5_LITE

namespace characters
{
	struct character_data_t
	{
		const char* name;
		const char* model;
		const char* voice_prefix;
		std::vector<const char*> maps;
	};

	struct character_group_t
	{
		const char* option_name;
		std::vector<const char*> character_names;
	};
}

#endif
