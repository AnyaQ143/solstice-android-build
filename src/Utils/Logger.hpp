#pragma once
#include <android/log.h>
#include <string>
#include <spdlog/spdlog.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "Solstice", __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, "Solstice", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "Solstice", __VA_ARGS__)
namespace Logger {
    inline void log(const std::string& msg) { LOGI("%s", msg.c_str()); }
}
