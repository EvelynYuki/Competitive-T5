#pragma once

// version information
#define T5M_VERSION "1.0"
#define T5M_DEBUG 1

// watermark strings
#define T5M_NAME "T5-Mod"
#define T5M_WATERMARK_FULL T5M_NAME " " T5M_VERSION

#define WIN32_LEAN_AND_MEAN

// minhook
#include <MinHook.h>
#pragma comment(lib, "minhook.lib")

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
#include <chrono>
#include <mutex>
#include <fstream>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <random>
#include <array>
#include <unordered_set>

// t5m
#include <plutonium_sdk.hpp>
#include <game/structs.hpp>
#include <game/game.hpp>

using namespace plutonium::sdk::interfaces;
using namespace plutonium::sdk::types;
using namespace std::chrono_literals;

// useful macros
#define UNUSED(x) (void)(x)
#define SHOW_ERROR(msg) MessageBoxA(nullptr, msg, T5M_NAME, MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_INFO(msg) MessageBoxA(nullptr, msg, T5M_NAME, MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_MSG(msg) MessageBoxA(nullptr, msg, T5M_NAME, MB_OK | MB_SETFOREGROUND | MB_TOPMOST);