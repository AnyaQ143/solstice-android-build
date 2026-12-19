#pragma once
#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include <cstdio>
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
#define VK_HOME 0x24
#endif

template<size_t N, typename... Args>
inline int sprintf_s(char (&buf)[N], const char* fmt, Args... args) {
    return snprintf(buf, N, fmt, args...);
}
template<typename... Args>
inline int sprintf_s(char* buf, size_t size, const char* fmt, Args... args) {
    return snprintf(buf, size, fmt, args...);
}
