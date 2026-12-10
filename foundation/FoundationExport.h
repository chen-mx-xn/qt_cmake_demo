#ifndef _FOUNDATION_EXPORT_H_
#define _FOUNDATION_EXPORT_H_

// 动态库符号导出宏:foundation 目标自身编译时定义 FOUNDATION_LIBRARY 走 dllexport,消费方走 dllimport
#if defined(_WIN32)
#if defined(FOUNDATION_LIBRARY)
#define FOUNDATION_API __declspec(dllexport)
#else
#define FOUNDATION_API __declspec(dllimport)
#endif
#else
#define FOUNDATION_API
#endif

#endif
