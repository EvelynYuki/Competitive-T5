#pragma once

// various version types
#define T5M_RELEASE 0x1
#define T5M_DEBUG 0x2
#define T5M_SOUND_DEBUG 0x3

// version information
#define T5M_VERSION "r1221"
#define T5M_VERSION_TYPE T5M_DEBUG

// watermark strings
#define T5M_WATERMARK_SHORT "T5-Mod"
#define T5M_WATERMARK_FULL T5M_WATERMARK_SHORT " " T5M_VERSION

#define T5M_CONSOLE_TITLE T5M_WATERMARK_SHORT " Console"
#define T5M_WINDOW_TITLE "Call of Duty: Black Ops (T5-Mod)"
#define T5M_CONSOLE_PREFIX "^2" T5M_VERSION "^3"

#define WIN32_LEAN_AND_MEAN

// detours
#include <Detours.h>
#pragma comment(lib, "detours.lib")

// directx
#include <d3dx9.h>
#pragma comment(lib, "d3dx9.lib")

// imgui
#include <imgui.h>
#include <imgui_impl_dx9.h>
#include <imgui_impl_win32.h>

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
#include <mutex>
#include <fstream>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <random>
#include <array>
#include <unordered_set>

// t5m
#include "game/structs.hpp"
#include "game/game.hpp"

// useful macros
#define UNUSED(x) (void)(x)
#define LOG(fmt, ...) printf(fmt "\n", ##__VA_ARGS__)
#define SHOW_ERROR(msg) MessageBoxA(nullptr, msg, T5M_WATERMARK_SHORT, MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_INFO(msg) MessageBoxA(nullptr, msg, T5M_WATERMARK_SHORT, MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
#define SHOW_MSG(msg) MessageBoxA(nullptr, msg, T5M_WATERMARK_SHORT, MB_OK | MB_SETFOREGROUND | MB_TOPMOST);

// linkermod macros
#define ASSERT(cond)					if(!(cond)) shared_assert(__FILE__, __LINE__, #cond);
#define ASSERT_MSG_VA(cond, msg, ...)	if(!(cond)) shared_assert(__FILE__, __LINE__, "%s\n\n" msg, #cond, ##__VA_ARGS__);
#define ASSERT_MSG(cond, msg)			ASSERT_MSG_VA(cond, msg);

static void shared_assert(const char* file, const int line, const char* fmt, ...)
{
	char buffer[4096];
	char message[4096];

	va_list ap;
	va_start(ap, fmt);

	_vsnprintf_s(buffer, _TRUNCATE, fmt, ap);
	sprintf_s(message, "%s(%d):\n\n%s", file, line, buffer);

	MessageBoxA(nullptr, message, "ASSERTION", MB_ICONERROR);

	if (IsDebuggerPresent())
	{
		__debugbreak();
	}

	ExitProcess(1);
}