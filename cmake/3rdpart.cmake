# 第三方依赖集中声明处:上层 CMakeLists 只 include 本文件,
# 不在根 CMakeLists 里散写依赖路径/属性(新增依赖只动这里)

set(THIRDPART_DIR ${CMAKE_CURRENT_SOURCE_DIR}/3rdpart)

# 预编译导入目标不携带 INTERFACE_INCLUDE_DIRECTORIES,
# 消费方需要在 target_include_directories 里显式加入这些目录
set(TINYLOG_INCLUDE_DIR ${THIRDPART_DIR}/tinylog/include)
set(TINYLOG_LIB_DIR ${THIRDPART_DIR}/tinylog/lib/Windows)
set(TINYFMT_INCLUDE_DIR ${THIRDPART_DIR}/tinyfmt/include)

# ---- 方式一:预编译静态库(源工程的实际用法)----
# 无后缀 IMPORTED_LOCATION 作为未匹配配置(RelWithDebInfo/MinSizeRel)的兜底,复用 Release 库
if(EXISTS "${TINYLOG_LIB_DIR}/Release/tinylog.lib")
    add_library(tinylog STATIC IMPORTED GLOBAL)
    set_target_properties(tinylog PROPERTIES
        IMPORTED_LOCATION "${TINYLOG_LIB_DIR}/Release/tinylog.lib"
        IMPORTED_LOCATION_DEBUG "${TINYLOG_LIB_DIR}/Debug/tinylog.lib"
        IMPORTED_LOCATION_RELEASE "${TINYLOG_LIB_DIR}/Release/tinylog.lib"
    )
else()
    # 示例仓库不携带预编译 .lib:退回源码构建,保证 demo 开箱即可构建。
    # 接入真实项目时把 3rdpart/<lib>/{include,lib/Windows} 放齐,本分支自动失效,可整段删除
    message(STATUS "tinylog: prebuilt lib not found, building from vendored source (demo fallback)")
    add_subdirectory(${THIRDPART_DIR}/tinylog ${CMAKE_BINARY_DIR}/3rdpart/tinylog)
endif()

# ---- 方式二:纯头文件库(INTERFACE IMPORTED,只带包含路径)----
add_library(tinyfmt INTERFACE IMPORTED GLOBAL)
set_target_properties(tinyfmt PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${TINYFMT_INCLUDE_DIR}"
)
