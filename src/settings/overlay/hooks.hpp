#pragma once

namespace overlay::hooks
{
	extern unsigned int* hook_table;

	void init();
	void shutdown();
}
