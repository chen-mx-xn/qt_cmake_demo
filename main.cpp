#include <windows.h>

#include "app/App.h"

// WIN32 子系统入口:与源工程一致(无控制台窗口),日志落 %LOCALAPPDATA%/qt_cmake_demo/logs
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    return App::instance().run();
}
