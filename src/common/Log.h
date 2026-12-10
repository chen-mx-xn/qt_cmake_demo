#ifndef QT_CMAKE_DEMO_COMMON_LOG_H
#define QT_CMAKE_DEMO_COMMON_LOG_H

#include "tinylog/tinylog.h"

// 业务日志统一入口:不直接调第三方日志库,换实现(如 spdlog)时只改本文件
#define LOG_INFO(...) ::tinylog::write("info", __FILE__, __LINE__, __VA_ARGS__)
#define LOG_WARN(...) ::tinylog::write("warn", __FILE__, __LINE__, __VA_ARGS__)
#define LOG_ERROR(...) ::tinylog::write("error", __FILE__, __LINE__, __VA_ARGS__)

#endif
