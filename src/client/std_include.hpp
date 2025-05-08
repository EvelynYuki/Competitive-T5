#pragma once

#define T5M_DEBUG 1 // release = 0 | develop = 1

#define WIN32_LEAN_AND_MEAN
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
#include <algorithm>

// useful macros
#define UNUSED(x) (void)(x)
#define LOG(fmt, ...) printf("[T5-Mod]: " fmt "\n", ##__VA_ARGS__)