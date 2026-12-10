#ifndef QT_CMAKE_DEMO_FOUNDATION_FOUNDATION_H
#define QT_CMAKE_DEMO_FOUNDATION_FOUNDATION_H

#include "FoundationExport.h"

// 进程内共享状态:exe 与各插件链接同一份 foundation.dll 才能看到同一个计数,
// 这是 foundation 必须构建为 SHARED 的原因
namespace foundation {

FOUNDATION_API int bumpSharedCounter();

FOUNDATION_API int sharedCounter();

} // namespace foundation

#endif
