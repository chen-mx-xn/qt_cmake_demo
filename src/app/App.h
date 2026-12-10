#ifndef QT_CMAKE_DEMO_APP_APP_H
#define QT_CMAKE_DEMO_APP_APP_H

// 应用生命周期:初始化日志/路径,装载插件,进入主循环
class App {
public:
    static App& instance();

    int run();

private:
    App() = default;
};

#endif
