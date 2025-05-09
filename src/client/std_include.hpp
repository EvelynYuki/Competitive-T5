#pragma once

#define T5M_DEBUG 1 // release = 0 | develop = 1
#define T5M_VERSION "1007"

#define DLL_EXPORT extern "C" __declspec(dllexport)

#define WIN32_LEAN_AND_MEAN

#include <WinSock2.h>
#include <Windows.h>
#include <wincrypt.h>

#ifdef max
#undef max
#endif

#ifdef min
#undef min
#endif

#undef GetObject

#include <algorithm>
#include <format>
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <map>
#include <sstream>
#include <cstdio>
#include <filesystem>
#include <winternl.h>
#include <intrin.h>
#include <cstddef>
#include <functional>
#include <mutex>
#include <shellapi.h>
#include <fstream>
#include <type_traits>
#include <unordered_map>
#include <utility>

#pragma comment(lib, "ntdll.lib")
#pragma comment(lib, "Crypt32.lib")
#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "dbghelp.lib")

#pragma warning(disable : 4100)
#pragma warning(disable : 4244)

// t5m
#include "game/structs.hpp"
#include "game/game.hpp"

// useful macros
#define UNUSED(x) (void)(x)
#define LOG(fmt, ...) printf("[T5-Mod]: " fmt "\n", ##__VA_ARGS__)
#define SHOW_ERROR(msg) MessageBoxA(nullptr, msg, "T5-Mod", MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_INFO(msg) MessageBoxA(nullptr, msg, "T5-Mod", MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_MSG(msg) MessageBoxA(nullptr, msg, "T5-Mod", MB_OK | MB_SETFOREGROUND | MB_TOPMOST);