#include "Version.h"
#include "foundation/Foundation.h"
#include "plugin/Plugin.h"

extern "C" __declspec(dllexport) const plugin::Info* getPluginInfo() {
    // 静态对象由本 DLL 持有,指针在卸载前始终有效;主程序持有时不得提前 FreeLibrary
    static const plugin::Info info {
        "SamplePlugin",
        APP_VERSION_STRING(),
        foundation::bumpSharedCounter(), // 装载时 +1,主程序据此确认共享的是同一份 foundation.dll
    };
    return &info;
}
