# 插件源码统一按 UTF-8 编译:消除中文注释/字面量的 C4819 警告
if(MSVC)
    add_compile_options(/utf-8)
endif()

add_subdirectory(sample)
