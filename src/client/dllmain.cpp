#include <std_include.hpp>

#include "steam/steam.hpp"

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved)
{
	if (reason)
	{
		return steam::hook();
	}
	return FALSE;
}