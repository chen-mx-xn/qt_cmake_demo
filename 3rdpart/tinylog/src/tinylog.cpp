#include "tinylog/tinylog.h"

#include <windows.h>

#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <mutex>

namespace {

std::mutex g_mutex;
std::ofstream g_file;

std::string nowString() {
    const auto now = std::chrono::system_clock::now();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
    const std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::tm local {};
    localtime_s(&local, &time);

    char buffer[32] = {};
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &local);
    char full[48] = {};
    std::snprintf(full, sizeof(full), "%s.%03lld", buffer, static_cast<long long>(ms.count()));
    return full;
}

} // namespace

namespace tinylog {

void init(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_file.is_open()) {
        g_file.close();
    }
    g_file.open(filePath, std::ios::out | std::ios::app);
}

void shutdown() {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_file.is_open()) {
        g_file.flush();
        g_file.close();
    }
}

void write(const char* level, const char* file, int line, const char* fmt, ...) {
    char body[2048] = {};
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(body, sizeof(body), fmt, args);
    va_end(args);

    const std::string text = nowString() + " [" + level + "] " + file + ":" + std::to_string(line) + " " + body + "\n";

    std::lock_guard<std::mutex> lock(g_mutex);
    ::OutputDebugStringA(text.c_str());
    if (g_file.is_open()) {
        g_file << text;
        g_file.flush();
    }
}

} // namespace tinylog
