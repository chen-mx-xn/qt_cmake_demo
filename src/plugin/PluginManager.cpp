#include "plugin/PluginManager.h"

#include <system_error>
#include <vector>

#include "common/Log.h"
#include "common/PathUtil.h"

namespace plugin {

PluginManager& PluginManager::instance() {
    static PluginManager manager;
    return manager;
}

std::vector<LoadedPlugin> PluginManager::loadAll() {
    std::vector<LoadedPlugin> loaded;

    std::error_code ec;
    const std::filesystem::path dir = common::exeDir() / "plugins";
    if (!std::filesystem::is_directory(dir, ec)) {
        LOG_WARN("plugin dir not found: %s", dir.string().c_str());
        return loaded;
    }

    for (const std::filesystem::directory_entry& entry : std::filesystem::recursive_directory_iterator(dir, ec)) {
        if (!entry.is_regular_file(ec) || entry.path().extension() != L".dll") {
            continue;
        }

        HMODULE module = ::LoadLibraryW(entry.path().c_str());
        if (module == nullptr) {
            LOG_WARN("load %s failed, GetLastError=%lu", entry.path().string().c_str(), ::GetLastError());
            continue;
        }

        const auto entryFn = reinterpret_cast<EntryFn>(::GetProcAddress(module, kEntryName));
        if (entryFn == nullptr) {
            LOG_WARN("not a plugin, entry %s missing: %s", kEntryName, entry.path().string().c_str());
            ::FreeLibrary(module);
            continue;
        }

        const Info* info = entryFn();
        if (info == nullptr || info->name == nullptr) {
            LOG_WARN("plugin returned empty info: %s", entry.path().string().c_str());
            ::FreeLibrary(module);
            continue;
        }

        LOG_INFO("plugin loaded: %s %s (sharedCounter=%d)", info->name, info->version == nullptr ? "" : info->version, info->sharedCounter);
        loaded.push_back({ info->name, info->version == nullptr ? "" : info->version });
        modules_.push_back(module);
    }

    return loaded;
}

} // namespace plugin
