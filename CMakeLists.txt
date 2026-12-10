cmake_minimum_required(VERSION 3.19)

# ---- 从 Version.h 解析版本号(单一版本来源,代码宏与 exe 属性共用)----
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/Version.h" _version_h)
string(REGEX MATCH "#define[ \t]+APP_VERSION_MAJOR[ \t]+([0-9]+)" _match "${_version_h}")
if(NOT _match)
    message(FATAL_ERROR "Failed to parse APP_VERSION_MAJOR from Version.h")
endif()
set(APP_VERSION_MAJOR ${CMAKE_MATCH_1})
string(REGEX MATCH "#define[ \t]+APP_VERSION_MINOR[ \t]+([0-9]+)" _match "${_version_h}")
if(NOT _match)
    message(FATAL_ERROR "Failed to parse APP_VERSION_MINOR from Version.h")
endif()
set(APP_VERSION_MINOR ${CMAKE_MATCH_1})
string(REGEX MATCH "#define[ \t]+APP_VERSION_PATCH[ \t]+([0-9]+)" _match "${_version_h}")
if(NOT _match)
    message(FATAL_ERROR "Failed to parse APP_VERSION_PATCH from Version.h")
endif()
set(APP_VERSION_PATCH ${CMAKE_MATCH_1})
# 第 4 段修订号可缺省(缺省按 0):正常发布不写,hotfix 时在 Version.h 里给出
string(REGEX MATCH "#define[ \t]+APP_VERSION_BUILD[ \t]+([0-9]+)" _match "${_version_h}")
if(_match)
    set(APP_VERSION_BUILD ${CMAKE_MATCH_1})
else()
    set(APP_VERSION_BUILD 0)
endif()
message(STATUS "qt_cmake_demo version ${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_PATCH}.${APP_VERSION_BUILD} (from Version.h)")
unset(_version_h)
unset(_match)

project(qt_cmake_demo
    VERSION ${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_PATCH}.${APP_VERSION_BUILD}
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# MSVC:/FS 串行化 PDB 写入(经 mspdbsrv 中转),避免多 cl.exe 并发写同一 PDB 报 C1041;
# /utf-8 统一源码与执行字符集为 UTF-8,消除中文注释/字面量的 C4819
if(MSVC)
    add_compile_options(/FS /utf-8)
endif()

# Version.h 变更时自动重新运行 CMake,保证 exe 属性中的版本同步
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Version.h")

# ---- 短提交号(关于弹窗/日志里的版本括注)----
# 配置期取 8 位短哈希;取不到(无 git/非仓库)留空,展示侧省略括号
find_package(Git QUIET)
set(APP_GIT_COMMIT "")
if(Git_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --short=8 HEAD
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        RESULT_VARIABLE _git_result
        OUTPUT_VARIABLE _git_commit
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    if(_git_result EQUAL 0)
        set(APP_GIT_COMMIT ${_git_commit})
    endif()
    # 每次提交/切分支后让 CMake 自动重跑,提交号才不会停在旧值(HEAD 指向 ref 文件)
    set(_git_dir "${CMAKE_CURRENT_SOURCE_DIR}/.git")
    if(EXISTS "${_git_dir}/HEAD")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_git_dir}/HEAD")
        file(READ "${_git_dir}/HEAD" _git_head)
        if(_git_head MATCHES "ref: +(.+)")
            string(STRIP "${CMAKE_MATCH_1}" _git_ref)
            if(EXISTS "${_git_dir}/${_git_ref}")
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_git_dir}/${_git_ref}")
            endif()
        endif()
    endif()
endif()
message(STATUS "qt_cmake_demo git commit ${APP_GIT_COMMIT}")

# ---- 程序属性(写入 exe 的 Windows 版本资源,资源管理器"详细信息"可见)----
# 版本号来自 Version.h;以下为描述性信息,值请保持 ASCII(rc.exe 对非 ASCII 编码敏感)
set(PROJECT_COMPANY "qt_cmake_demo") # 公司名称
set(PROJECT_COPYRIGHT "Copyright (C) 2026 qt_cmake_demo") # 版权
set(PROJECT_DESCRIPTION "qt_cmake_demo - CMake architecture demo without Qt") # 文件说明
set(PROJECT_PRODUCT "qt_cmake_demo") # 产品名称
set(APP_ICON_PATH "${CMAKE_CURRENT_SOURCE_DIR}/res/app.ico") # exe 图标(嵌入 rc 资源)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/version_info.rc.in
    ${CMAKE_CURRENT_BINARY_DIR}/version_info.rc
    @ONLY
)

# 安装包版本:同一份版本号导出给 Inno Setup(生成物放到 bin/,与打包输入同目录),
# 避免 .iss 手写版本号与 Version.h 脱节
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/version.iss.in
    ${CMAKE_SOURCE_DIR}/bin/version.iss
    @ONLY
)

set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 第三方依赖(预编译库/头文件库)集中声明,路径变量与 IMPORTED 目标都从这里出
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/3rdpart.cmake)

# ---- 主程序:WIN32 子系统 exe,与源工程同构(无 Qt,故不用 qt_add_executable)----
add_executable(${PROJECT_NAME}
    WIN32 MACOSX_BUNDLE
    main.cpp
    ${CMAKE_CURRENT_BINARY_DIR}/version_info.rc
)

# 各源码目录用 target_sources 显式登记文件;新增/删除源文件须改对应目录的 CMakeLists.txt
add_subdirectory(src/common)
add_subdirectory(src/plugin)
add_subdirectory(src/app)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR} # 仓库根目录:Version.h 是版本单一来源,供任意位置的源码包含
    ${SOURCE_DIR}
    ${TINYLOG_INCLUDE_DIR}
    ${TINYFMT_INCLUDE_DIR}
)

# 空值不透传:VS 生成器对空 /D 宏处理不稳,留空时由 Version.h 的兜底宏补 ""
if(APP_GIT_COMMIT)
    target_compile_definitions(${PROJECT_NAME} PRIVATE APP_GIT_COMMIT="${APP_GIT_COMMIT}")
endif()

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    tinylog
    tinyfmt
    foundation
)

# 公共基础动态库:须在 plugins 之前定义,供主程序与插件链接同一份
add_subdirectory(foundation)

# 插件:每个厂商一个子目录,各自输出到 bin/plugins/<name>/
add_subdirectory(plugins)

# exe 统一输出到项目根目录 bin/;Debug 名为 qt_cmake_demoD.exe
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/bin
    OUTPUT_NAME ${PROJECT_NAME}$<$<CONFIG:Debug>:D>
)

include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
