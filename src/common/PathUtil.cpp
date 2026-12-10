#include "common/PathUtil.h"

#include <windows.h>

#include <shlobj.h>

#include <system_error>

#include "Version.h"

namespace common {
namespace {

std::filesystem::path modulePath() {
    std::wstring buffer(MAX_PATH, L'\0');
    // GetModuleFileNameW 返回长度等于缓冲区时表示被截断,按 2 倍扩容重试
    for (;;) {
        const DWORD length = ::GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (length == 0) {
            return {};
        }
        if (length < buffer.size()) {
            buffer.resize(length);
            return std::filesystem::path(buffer);
        }
        buffer.resize(buffer.size() * 2);
    }
}

} // namespace

std::filesystem::path exeDir() {
    return modulePath().parent_path();
}

std::filesystem::path dataDir() {
    PWSTR raw = nullptr;
    std::filesystem::path dir;
    if (SUCCEEDED(::SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &raw))) {
        dir = std::filesystem::path(raw) / APP_NAME;
    }
    ::CoTaskMemFree(raw);

    if (dir.empty()) {
        dir = exeDir();
    }
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    return dir;
}

std::filesystem::path logDir() {
    const std::filesystem::path dir = dataDir() / "logs";
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    return dir;
}

} // namespace common
