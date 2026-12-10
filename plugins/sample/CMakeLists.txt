cmake_minimum_required(VERSION 3.19)

project(SamplePlugin LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PROJECT_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/src)

add_library(${PROJECT_NAME} SHARED
    src/SamplePlugin.cpp
)

# Windows 下 DLL 是 RUNTIME 产物(导入库 .lib 才是 LIBRARY 产物),
# 因此需设置 RUNTIME_OUTPUT_DIRECTORY;逐配置显式指定可避免 VS 追加 $(Configuration) 子目录
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/plugins/sample
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/bin/plugins/sample
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/bin/plugins/sample
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/plugins/sample
    LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/bin/plugins/sample
    LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/bin/plugins/sample
    OUTPUT_NAME ${PROJECT_NAME}$<$<CONFIG:Debug>:D>
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_INCLUDE_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE foundation)

# ---- 真实插件的厂商 SDK 依赖模板(本 demo 无 SDK,故注释保留写法)----
# 依赖库按 Debug/Release 子目录存放时,VS 多配置生成器的 CMAKE_BUILD_TYPE 为空,
# 不能用它拼路径,须逐配置显式指定(无后缀项作为其余配置的兜底)
# set(DEP_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dep/include)
# set(DEP_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dep/lib)
# set(DEP_DLL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dep/dll)
#
# add_library(vendorsdk SHARED IMPORTED)
# set_target_properties(vendorsdk PROPERTIES
#     IMPORTED_IMPLIB "${DEP_LIB_DIR}/VendorSdk.lib"
#     IMPORTED_IMPLIB_DEBUG "${DEP_LIB_DIR}/VendorSdkd.lib"
#     IMPORTED_IMPLIB_RELEASE "${DEP_LIB_DIR}/VendorSdk.lib"
#     IMPORTED_LOCATION "${DEP_DLL_DIR}/VendorSdk.dll"
#     IMPORTED_LOCATION_DEBUG "${DEP_DLL_DIR}/VendorSdkd.dll"
#     IMPORTED_LOCATION_RELEASE "${DEP_DLL_DIR}/VendorSdk.dll"
# )
# target_include_directories(${PROJECT_NAME} PRIVATE ${DEP_INCLUDE_DIR})
# target_link_libraries(${PROJECT_NAME} PRIVATE vendorsdk)
#
# # 运行时 DLL 随插件同目录部署(导入库只管链接,运行期靠同目录隐式加载)
# add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#         "${DEP_DLL_DIR}/VendorSdk$<$<CONFIG:Debug>:d>.dll"
#         "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
#     COMMENT "Copying vendor runtime DLL to plugin output directory"
# )
