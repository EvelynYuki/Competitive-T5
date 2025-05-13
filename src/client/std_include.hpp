#pragma once

#define T5M_DEBUG 0 // release = 0 | develop = 1 | testing = 2
#define T5M_VERSION "r1055"

// watermark stuff
#define T5M_WATERMARK_SHORT "T5-Mod"
#define T5M_WATERMARK_FULL T5M_WATERMARK_SHORT " " T5M_VERSION

#define T5M_CONSOLE_TITLE T5M_WATERMARK_FULL " Console"
#define T5M_WINDOW_TITLE T5M_WATERMARK_FULL
#define T5M_CONSOLE_PREFIX "^2" T5M_WATERMARK_FULL "^3"

#define WIN32_LEAN_AND_MEAN

// detours
#pragma comment(lib, "detours.lib")
#include "Detours.h"

#ifdef max
#undef max
#endif

#ifdef min
#undef min
#endif

#undef GetObject

#include <cassert>
#include <windows.h>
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
#include <fstream>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <random>
#include <array>

// t5m
#include "game/structs.hpp"
#include "game/game.hpp"

// useful macros
#define UNUSED(x) (void)(x)
#define LOG(fmt, ...) printf(fmt "\n", ##__VA_ARGS__)
#define SHOW_ERROR(msg) MessageBoxA(nullptr, msg, T5M_WATERMARK_SHORT, MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_INFO(msg) MessageBoxA(nullptr, msg, T5M_WATERMARK_SHORT, MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_MSG(msg) MessageBoxA(nullptr, msg, T5M_WATERMARK_SHORT, MB_OK | MB_SETFOREGROUND | MB_TOPMOST);