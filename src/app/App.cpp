#include "app/App.h"

#include <windows.h>

#include <string>
#include <vector>

#include "Version.h"
#include "common/Log.h"
#include "common/PathUtil.h"
#include "foundation/Foundation.h"
#include "plugin/PluginManager.h"
#include "tinyfmt/fmt.h"

namespace {

std::wstring toWide(const std::string& text) {
    if (text.empty()) {
        return {};
    }
    const int length = ::MultiByteToWideChar(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring wide(static_cast<std::size_t>(length), L'\0');
    ::MultiByteToWideChar(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), wide.data(), length);
    return wide;
}

} // namespace

App& App::instance() {
    static App app;
    return app;
}

int App::run() {
    const std::filesystem::path logFile = common::logDir() / (std::string(APP_NAME) + ".log");
    tinylog::init(logFile.string());
    LOG_INFO("app start, version %s, build %d, git '%s'", APP_VERSION_STRING(), APP_VERSION_BUILD, APP_GIT_COMMIT);

    const std::vector<plugin::LoadedPlugin> plugins = plugin::PluginManager::instance().loadAll();
    std::vector<std::string> pluginNames;
    pluginNames.reserve(plugins.size());
    for (const plugin::LoadedPlugin& item : plugins) {
        pluginNames.push_back(item.name + " " + item.version);
    }

    // 注意 APP_VERSION_STRING() 是括号包裹的字面量表达式,不能与相邻字面量拼接
    std::string message = std::string(APP_NAME) + " " + APP_VERSION_STRING();
    if (APP_GIT_COMMIT[0] != '\0') {
        message += std::string(" (") + APP_GIT_COMMIT + ")";
    }
    message += "\n\nplugins: " + (pluginNames.empty() ? std::string("(none)") : tinyfmt::join(pluginNames, ", "));
    message += "\nshared counter: " + std::to_string(foundation::sharedCounter());
    message += "\nlog: " + logFile.string();

    LOG_INFO("%s", message.c_str());
    ::MessageBoxW(nullptr, toWide(message).c_str(), L"qt_cmake_demo", MB_OK | MB_ICONINFORMATION);

    tinylog::shutdown();
    return 0;
}
