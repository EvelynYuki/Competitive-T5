#pragma once

// windows libs
#define WIN32_LEAN_AND_MEAN

#define MIN_PLUTO_VER 5246

//#define CT5_DEBUG
//#define SOUND_DEBUG

// directx
#include <d3dx9.h>
#pragma comment(lib, "d3dx9.lib")

// libs
#include <imgui.h>
#include <backends/imgui_impl_win32.h>
#include <backends/imgui_impl_dx9.h>

#include <MinHook.h>
#pragma comment(lib, "minhook.lib")
#pragma comment(lib, "Shell32.lib")

#include <cassert>
#include <windows.h>
#include <windowsx.h>
#include <ShlObj.h>
#include <shellapi.h>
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
#include <TlHelp32.h>
#include <lmcons.h>

// pluto plugin sdk
#include <plutonium_sdk.hpp>

using namespace plutonium::sdk::interfaces;
using namespace plutonium::sdk::types;
using namespace std::chrono_literals;

// plugin
#include <game/structs.hpp>
#include <game/game.hpp>
#include <game/rendering.hpp>
#include <loader/component_loader.hpp>
#include <settings/settings.hpp>
#include <version.hpp>
#include <plugin.hpp>

#define SHOW_INFO(msg) \
	MessageBoxA(nullptr, msg, "Competitive T5", MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);

#define SHOW_ERROR(msg) \
	MessageBoxA(nullptr, msg, "Competitive T5", MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
