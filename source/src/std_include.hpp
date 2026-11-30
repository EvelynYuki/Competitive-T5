#pragma once

#define WIN32_LEAN_AND_MEAN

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
#include <set>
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

// plugin libraries
#include <d3d9.h>
#pragma comment(lib, "d3d9.lib")

#include <imgui.h>
#include <backends/imgui_impl_win32.h>
#include <backends/imgui_impl_dx9.h>

#include <MinHook.h>
#pragma comment(lib, "minhook.lib")
#pragma comment(lib, "Shell32.lib")

#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")

#define RAPIDJSON_NOEXCEPT
#define RAPIDJSON_ASSERT(cond) if (cond); else throw std::runtime_error("rapidjson assert fail");

#include <rapidjson/document.h>
#include <rapidjson/prettywriter.h>
#include <rapidjson/stringbuffer.h>

// need to interact with all of these everywhere
#include <plutonium_sdk.hpp>

using namespace plutonium::sdk::interfaces;
using namespace plutonium::sdk::types;
using namespace std::chrono_literals;

#include <version.hpp>
#include <plugin.hpp>

#include <game/structs.hpp>
#include <game/game.hpp>
#include <game/drawing.hpp>

#include <utils/io.hpp>
#include <utils/hook.hpp>
#include <utils/string.hpp>

#include <loader/component_loader.hpp>
#include <settings/settings.hpp>

#include "game/command.hpp"

#define LOG_INFO(fmt, ...)  plugin::get()->get_interface()->logging()->info(std::format(fmt, __VA_ARGS__))
#define LOG_WARN(fmt, ...)  plugin::get()->get_interface()->logging()->warn(std::format(fmt, __VA_ARGS__))
#define LOG_ERROR(fmt, ...) plugin::get()->get_interface()->logging()->error(std::format(fmt, __VA_ARGS__))

#define REPOSITORY_URL "https://github.com/EvelynYuki/Competitive-T5"
