#pragma once

// version information
#define PLUGIN_NAME "Competitive-T5"
#define PLUGIN_VERSION "1.4.2"
#define PLUGIN_DEBUG 1

//#define BLACK_SCREEN_EXPERIMENT 1
//#define DVAR_WATCHER_EXPERIMENT 1
//#define NOTIFY_WATCHER_EXPERIMENT 1

#define WIN32_LEAN_AND_MEAN

// imgui
#include <imgui.h>
#include <backends/imgui_impl_win32.h>
#include <backends/imgui_impl_dx9.h>

// direct3d
#include <d3d9.h>
#pragma comment(lib, "d3d9.lib")

// minhook
#include <MinHook.h>
#pragma comment(lib, "minhook.lib")

#include <cassert>
#include <windows.h>
#include <ShlObj.h>
#include <winternl.h>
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
#include <condition_variable>
#include <variant>

// plugin
#include <plutonium_sdk.hpp>
#include <game/structs.hpp>
#include <game/game.hpp>

using namespace plutonium::sdk::interfaces;
using namespace plutonium::sdk::types;
using namespace std::chrono_literals;

#define UNUSED(x) (void)(x)
#define SHOW_INFO(msg) MessageBoxA(nullptr, msg, PLUGIN_NAME, MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_ERROR(msg) MessageBoxA(nullptr, msg, PLUGIN_NAME, MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);