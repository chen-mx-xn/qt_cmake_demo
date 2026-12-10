# AGENTS.md

本文件为 AI 编码代理(及新贡献者)提供本仓库的工作约定。改动前请先阅读「关键约定」。

## 项目概述

- CMake 工程架构 demo,**无 Qt 依赖**(目录名带 qt 仅为历史习惯,见 README)。
- 演示内容:版本号单一来源、第三方依赖集中声明、`foundation` / 主程序 / 插件三层结构、运行时插件机制。
- 语言标准 C++20;目标平台 Windows / MSVC 2022 x64;工程要求 CMake ≥ 3.19,使用 presets 需 ≥ 3.25。

## 构建与验证

```bash
cmake --preset msvc
cmake --build --preset msvc-debug    # 或 msvc-release
```

- 需要 Visual Studio 2022(生成器 "Visual Studio 17 2022",x64)。
- 产物统一输出到 `bin/`,Debug 产物带 `D` 后缀(如 `qt_cmake_demoD.exe`)。
- 本仓库暂无测试目标;修改后以编译通过为最低验证标准。

## 关键约定(改动前必读)

1. **版本号单一来源**:只改 `Version.h`。根 `CMakeLists.txt` 配置期解析它并同步到 exe 版本资源、代码宏与安装包版本(`CMAKE_CONFIGURE_DEPENDS` 会自动重跑 CMake)。禁止在其他文件写死版本号。
2. **第三方依赖只在 `cmake/3rdpart.cmake` 声明**:新增/调整依赖只改该文件,不要在子目录 CMakeLists 里散写 include/lib 路径。
3. **源文件用 `target_sources` 显式登记**:新增或删除 `.h/.cpp` 必须同步修改对应目录的 `CMakeLists.txt`;不使用 `file(GLOB)`。
4. **新增模块**:新建 `src/<module>/CMakeLists.txt`(插件则建 `plugins/<name>/`),根 `CMakeLists.txt` 加 `add_subdirectory(...)`;插件还须在 `plugins/CMakeLists.txt` 登记一行。
5. **`foundation` 必须是 SHARED**:插件与主程序链接同一份 DLL 才能共享进程内状态(见 `foundation/Foundation.h` 的导出宏与 Debug 后缀约定)。
6. **资源模板值保持 ASCII**:`version_info.rc.in` 与 `cmake/version.iss.in` 中由 CMake 注入的值(`PROJECT_COMPANY` 等,定义在根 `CMakeLists.txt`)必须是 ASCII,rc.exe 对非 ASCII 编码敏感;中文只写在代码注释里。
7. **MSVC 编译选项**:`/FS /utf-8` 已在根 `CMakeLists.txt` 全局设置(PDB 并发写保护 + UTF-8 源码字符集),勿移除或重复添加。

## 代码风格

- 以仓库根目录 `.clang-format` 为准;类名 PascalCase、函数与变量 snake_case、常量 `k` 前缀。
- 头文件用 `#ifndef` 守卫;声明在头文件、实现在 `.cpp`;头文件内用前置声明减少 include。
- 优先 RAII、range-for、`std::optional`、结构化绑定;所有权默认 `std::unique_ptr`,禁裸 `new/delete`。
- 注释用中文;标识符、API 名与 commit message 用英文。
- 头文件中不用 `using namespace;`。

## 文件边界

- `build/`、`bin/`、`.cache/` 为生成物/本地缓存:不要提交,不要手工编辑。
- `3rdpart/` 是依赖占位:`tinylog` 当前走源码兜底分支(仓库不带预编译 `.lib`),`tinyfmt` 为纯头文件库;接入真实项目只改 `cmake/3rdpart.cmake`,兜底分支可整段删除。
- `res/app.ico` 为 exe 图标,经 `version_info.rc.in` 嵌入,替换时保持同名同格式。
