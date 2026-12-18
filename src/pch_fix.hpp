#pragma once
#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <functional>
#include <unordered_map>
#include <typeinfo>
#ifndef __forceinline
#define __forceinline inline __attribute__((always_inline))
#endif
#ifndef NOW
#define NOW std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count()
#endif
#ifndef VK_TAB
#define VK_TAB 0x09
#define VK_ESCAPE 0x1B
#define VK_SHIFT 0x10
#endif
