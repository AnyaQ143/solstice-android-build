#pragma once
namespace spdlog {
    template <typename... Args> inline void trace(Args&&...) {}
    template <typename... Args> inline void info(Args&&...) {}
    template <typename... Args> inline void warn(Args&&...) {}
    template <typename... Args> inline void error(Args&&...) {}
}
