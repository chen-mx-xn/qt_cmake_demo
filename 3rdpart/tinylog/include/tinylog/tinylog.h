#ifndef TINYLOG_TINYLOG_H
#define TINYLOG_TINYLOG_H

#include <string>

// 演示用极简日志库(仅示例:真实项目里这里是 spdlog/pugixml 等预编译库)
namespace tinylog {

// 打开日志文件(追加写);重复调用会先关闭旧文件
void init(const std::string& filePath);

void shutdown();

// printf 风格:write("info", __FILE__, __LINE__, "value=%d", 42)
void write(const char* level, const char* file, int line, const char* fmt, ...);

} // namespace tinylog

#endif
