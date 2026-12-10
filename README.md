# qt_cmake_demo

一个 **CMake 工程架构 demo**,无 Qt 依赖,演示以下工程骨架约定:

- 版本号单一来源(`Version.h` → CMake 解析 → exe 版本资源 / 代码宏 / 安装包版本)
- 预编译第三方依赖集中在 `cmake/3rdpart.cmake` 声明
- 公共基础动态库(`foundation`)+ 主程序 + 插件(`plugins/<name>/`)三层目标
- 各源码目录用 `target_sources` 显式登记源文件
- exe / DLL 统一输出到 `bin/`,Debug 产物带 `D` 后缀
- 配置经 `CMakePresets.json`(MSVC 2022 x64),`CMake ≥ 3.25` 跑 presets,工程本身要求 `≥ 3.19`

## 目录结构

```
qt_cmake_demo/
├─ CMakeLists.txt          # 根:版本解析 → 程序属性/rc → 主目标 → 子目录 → 输出/安装
├─ CMakePresets.json       # configure/build preset(VS 17 2022 x64)
├─ Version.h               # 版本号唯一来源(+ APP_NAME / APP_GIT_COMMIT 兜底)
├─ version_info.rc.in      # Windows 版本资源模板(configure_file 生成 version_info.rc)
├─ cmake/
│  ├─ 3rdpart.cmake        # 第三方依赖集中声明(预编译库 / 纯头文件库)
│  └─ version.iss.in       # 导出给 Inno Setup 的版本号(bin/version.iss)
├─ 3rdpart/                # 预编译依赖占位(本例用源码兜底分支,保证 demo 可构建)
│  ├─ tinylog/             # 静态库:include/ + src/ + CMakeLists.txt
│  └─ tinyfmt/             # 纯头文件库:include/tinyfmt/fmt.h
├─ res/app.ico             # exe 图标(嵌入 rc 资源)
├─ main.cpp                # wWinMain → App::run()
├─ foundation/             # SHARED:主程序与插件共用的进程内状态
├─ src/
│  ├─ common/              # 横切工具:Log.h(日志宏)、PathUtil
│  ├─ plugin/              # 插件契约 Plugin.h + PluginManager(扫描 bin/plugins)
│  └─ app/                 # App 生命周期
└─ plugins/
   └─ sample/              # 示例插件 DLL,输出到 bin/plugins/sample/
```

## 构建

```bash
cmake --preset msvc
cmake --build --preset msvc-debug      # 或 msvc-release
```

产物:

| 文件 | 说明 |
| --- | --- |
| `bin/qt_cmake_demoD.exe` | Debug 主程序(Release 为 `qt_cmake_demo.exe`) |
| `bin/foundationD.dll` | 公共基础动态库 |
| `bin/plugins/sample/SamplePluginD.dll` | 示例插件 |
| `bin/version.iss` | 由 `cmake/version.iss.in` 生成的安装包版本号 |

运行 exe 会弹出消息框,显示版本号、已装载插件、`foundation` 共享计数与日志路径;日志落在 `%LOCALAPPDATA%/qt_cmake_demo/logs/`。

## 关键设计点

**版本号只改 `Version.h`。** 根 `CMakeLists.txt` 在配置期用正则解析四段版本号(第 4 段可缺省,按 0 处理),同时喂给 `project(VERSION ...)`(→ `PROJECT_VERSION*`)、`version_info.rc.in`(→ exe 属性)、`version.iss.in`(→ 安装包);`CMAKE_CONFIGURE_DEPENDS` 保证改 `Version.h` 后自动重跑 CMake。代码侧走 `APP_VERSION_STRING()` 宏,CMake 不生成版本头。

**第三方依赖只在 `cmake/3rdpart.cmake` 出现。** 两种声明方式:

- 预编译静态库:`add_library(x STATIC IMPORTED GLOBAL)` + `IMPORTED_LOCATION_{DEBUG,RELEASE}`,无后缀项兜底未匹配配置;
- 纯头文件库:`add_library(x INTERFACE IMPORTED GLOBAL)` + `INTERFACE_INCLUDE_DIRECTORIES`。

预编译导入目标不带 `INTERFACE_INCLUDE_DIRECTORIES`,所以消费方仍需在 `target_include_directories` 里显式加 `*_INCLUDE_DIR`。demo 仓库不带 `.lib`,该分支自动退回 `3rdpart/tinylog` 源码构建,接入真实项目后删掉兜底分支即可。

**`foundation` 必须是 SHARED。** 插件与主程序链接同一份 DLL,才能共享进程内状态(示例用 `bumpSharedCounter()` 验证);同时导出宏(`FOUNDATION_LIBRARY` + `__declspec(dllexport/dllimport)`)与主程序 Debug 后缀约定也在这里体现。

**DLL 输出目录要显式写。** Windows 下 DLL 是 `RUNTIME` 产物,只设 `LIBRARY_OUTPUT_DIRECTORY` 不生效;逐配置写 `RUNTIME_OUTPUT_DIRECTORY_{DEBUG,RELEASE}` 可避免 VS 追加 `$(Configuration)` 子目录。

**新增模块/插件:**

1. 新建 `src/<module>/`(或 `plugins/<name>/`),写 `CMakeLists.txt`;
2. 模块用 `target_sources(${PROJECT_NAME} PRIVATE ...)` 登记 `.h/.cpp`(子目录写相对路径);
3. 根 `CMakeLists.txt` 里加 `add_subdirectory(...)`。插件还需在 `plugins/CMakeLists.txt` 里加一行。

## 可继续按需补齐的约定

- 文案常量头、错误码 X-macro 表(`src/common/error_code.h`);
- 崩溃转储(链接 `dbghelp`)、单实例检查。

`.clang-format` 已随 demo 提供,统一编码风格。
