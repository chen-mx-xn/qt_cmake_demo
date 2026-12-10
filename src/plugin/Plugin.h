#ifndef QT_CMAKE_DEMO_PLUGIN_PLUGIN_H
#define QT_CMAKE_DEMO_PLUGIN_PLUGIN_H

// 插件 ABI 契约(主程序与插件共享):入口导出名固定,LoadLibrary 后据此 GetProcAddress
namespace plugin {

inline constexpr char kEntryName[] = "getPluginInfo";

struct Info {
    const char* name;
    const char* version;
    int sharedCounter; // 调用 foundation::bumpSharedCounter() 后的值,用于验证 exe 与插件共用同一份 foundation.dll
};

using EntryFn = const Info* (*)();

} // namespace plugin

#endif
