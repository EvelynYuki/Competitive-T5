#include "std_include.hpp"

#include <windows.h>

int main()
{
    MessageBoxA(NULL, "Main called", "T5 Mod!!", MB_OK);
}

int __stdcall WinMain(HINSTANCE, HINSTANCE, PSTR, int)
{
    return main();
}