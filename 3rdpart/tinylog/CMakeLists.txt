add_library(tinylog STATIC
    src/tinylog.cpp
    include/tinylog/tinylog.h
)

# demo 兜底分支:库的使用方(主程序/foundation)通过 include 目录拿到头文件
target_include_directories(tinylog PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(tinylog PRIVATE /utf-8)
endif()
