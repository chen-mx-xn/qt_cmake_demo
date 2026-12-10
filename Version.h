#ifndef QT_CMAKE_DEMO_VERSION_H
#define QT_CMAKE_DEMO_VERSION_H

// 版本号唯一来源:改本文件后 CMake 自动重跑配置(见根 CMakeLists 的 CMAKE_CONFIGURE_DEPENDS),
// 同步到 exe 的 Windows 版本资源与代码中的 APP_VERSION_STRING()/APP_VERSION_STRING_FULL()

#define APP_VERSION_STR_EXPAND(arg) #arg
#define APP_VERSION_STR(arg) APP_VERSION_STR_EXPAND(arg)

#define APP_VERSION_MAJOR 0 // 主版本号(功能模块有较大变动或架构有调整时)
#define APP_VERSION_MINOR 1 // 次版本号(功能有一定增加或变化)
#define APP_VERSION_PATCH 0 // 补丁号(一般是 bug 修复)
// Windows 版本第 4 段(修订号):正常发布保持 0,同一 patch 的 hotfix 交付递增;
// 若代码不引用 APP_VERSION_STRING_FULL(),本行可整行省略,CMake 解析时按 0 处理
#define APP_VERSION_BUILD 0

// 三段口径:日志与 API 使用
#define APP_VERSION_STRING() (APP_VERSION_STR(APP_VERSION_MAJOR) "." APP_VERSION_STR(APP_VERSION_MINOR) "." APP_VERSION_STR(APP_VERSION_PATCH))

// 四段口径:仅 UI 展示使用
#define APP_VERSION_STRING_FULL()                                                                                                                              \
    (APP_VERSION_STR(APP_VERSION_MAJOR) "." APP_VERSION_STR(APP_VERSION_MINOR) "." APP_VERSION_STR(APP_VERSION_PATCH) "." APP_VERSION_STR(APP_VERSION_BUILD))

// 8 位短提交号:CMake 配置期用 git rev-parse 注入;取不到(无 git/非仓库)时为空
#ifndef APP_GIT_COMMIT
#define APP_GIT_COMMIT ""
#endif

// 应用名:同时用作 %LOCALAPPDATA% 下的数据目录名
#define APP_NAME "qt_cmake_demo"

#endif
