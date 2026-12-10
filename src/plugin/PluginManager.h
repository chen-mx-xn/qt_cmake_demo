#ifndef QT_CMAKE_DEMO_PLUGIN_PLUGINMANAGER_H
#define QT_CMAKE_DEMO_PLUGIN_PLUGINMANAGER_H

#include <windows.h>

#include <string>
#include <vector>

#include "plugin/Plugin.h"

namespace plugin {

struct LoadedPlugin {
    std::string name;
    std::string version;
};

// 插件发现与装载:扫描 bin/plugins/ 下一层子目录,按 Plugin.h 的契约取入口
class PluginManager {
public:
    static PluginManager& instance();

    std::vector<LoadedPlugin> loadAll();

private:
    PluginManager() = default;

    // 进程生命周期内保持加载:插件返回的 Info 由 DLL 持有,不能提前 FreeLibrary
    std::vector<HMODULE> modules_;
};

} // namespace plugin

#endif
