# 公共基础动态库:主程序与插件链接同一份,进程内共享状态(故必须 SHARED,不能做成静态库)
add_library(foundation SHARED
    Foundation.cpp
    Foundation.h
    FoundationExport.h
)

target_compile_definitions(foundation PRIVATE FOUNDATION_LIBRARY)

# 以仓库根为包含根,消费方统一 #include "foundation/Xxx.h"。
# 公开头若暴露第三方类型,其包含路径必须 PUBLIC 传递,否则消费方编译公开头时找不到头文件
target_include_directories(foundation
    PUBLIC ${CMAKE_SOURCE_DIR}
    PUBLIC ${TINYLOG_INCLUDE_DIR}
)

target_link_libraries(foundation PRIVATE tinylog)

if(MSVC)
    target_compile_options(foundation PRIVATE /utf-8)
endif()

# DLL 与 exe 同目录输出到 bin/,隐式加载;Debug 产物为 foundationD.dll,与主程序/插件的后缀约定一致
set_target_properties(foundation PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/bin
    OUTPUT_NAME foundation$<$<CONFIG:Debug>:D>
)
