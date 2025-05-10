#pragma once

#define T5M_DEBUG 1 // release = 0 | develop = 1
#define T5M_VERSION "r1007"

#define WIN32_LEAN_AND_MEAN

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
#include <fstream>
#include <type_traits>
#include <unordered_map>
#include <utility>

// t5m
#include "game/structs.hpp"
#include "game/game.hpp"

// useful macros
#define UNUSED(x) (void)(x)
#define LOG(fmt, ...) printf("[T5-Mod] " fmt "\n", ##__VA_ARGS__)
#define SHOW_ERROR(msg) MessageBoxA(nullptr, msg, "T5-Mod", MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_INFO(msg) MessageBoxA(nullptr, msg, "T5-Mod", MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_MSG(msg) MessageBoxA(nullptr, msg, "T5-Mod", MB_OK | MB_SETFOREGROUND | MB_TOPMOST);