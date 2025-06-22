#include <std_include.hpp>

#include "steam/steam.hpp"

BOOL APIENTRY DllMain(HMODULE module, const DWORD reason, LPVOID reserved)
{
	if (reason)
	{
		return steam::hook();
	}
	return FALSE;
}