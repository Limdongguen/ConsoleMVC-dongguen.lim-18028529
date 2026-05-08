#pragma once
#include <string>
#include <iostream>
#include <ctime>

namespace color {
    constexpr const char* RESET   = "\033[0m";
    constexpr const char* BOLD    = "\033[1m";
    constexpr const char* CYAN    = "\033[36m";
    constexpr const char* RED     = "\033[31m";
    constexpr const char* YELLOW  = "\033[33m";
    constexpr const char* GREEN   = "\033[32m";
    constexpr const char* MAGENTA = "\033[35m";
    constexpr const char* BLUE    = "\033[34m";
}

inline void printLine(char c = '=', int w = 62) {
    for (int i = 0; i < w; ++i) std::cout << c;
    std::cout << '\n';
}

inline std::string statusColored(const std::string& s) {
    if (s == "RESERVED")  return std::string(color::CYAN)    + s + color::RESET;
    if (s == "REJECTED")  return std::string(color::RED)     + s + color::RESET;
    if (s == "PRODUCING") return std::string(color::YELLOW)  + s + color::RESET;
    if (s == "CONFIRMED") return std::string(color::GREEN)   + s + color::RESET;
    if (s == "RELEASED")  return std::string(color::MAGENTA) + s + color::RESET;
    return s;
}

inline std::string stockStatusColored(const std::string& s) {
    if (s == "여유") return std::string(color::GREEN)  + s + color::RESET;
    if (s == "부족") return std::string(color::YELLOW) + s + color::RESET;
    if (s == "고갈") return std::string(color::RED)    + s + color::RESET;
    return s;
}

inline std::string nowStr() {
    std::time_t t = std::time(nullptr);
    struct tm tm_buf;
#ifdef _WIN32
    localtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm_buf);
    return std::string(buf);
}
