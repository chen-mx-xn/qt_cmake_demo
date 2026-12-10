#ifndef QT_CMAKE_DEMO_COMMON_PATHUTIL_H
#define QT_CMAKE_DEMO_COMMON_PATHUTIL_H

#include <filesystem>

namespace common {

// exe 所在目录(输出统一在 bin/)
std::filesystem::path exeDir();

// %LOCALAPPDATA%/qt_cmake_demo,不存在时创建
std::filesystem::path dataDir();

// dataDir()/logs,不存在时创建
std::filesystem::path logDir();

} // namespace common

#endif
