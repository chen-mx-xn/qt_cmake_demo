#ifndef TINYFMT_FMT_H
#define TINYFMT_FMT_H

#include <string>
#include <string_view>
#include <vector>

// 演示用纯头文件库(仅示例:真实项目里这里是 nlohmann/json 这类 header-only 依赖)
namespace tinyfmt {

inline std::string join(const std::vector<std::string>& items, std::string_view separator) {
    std::string result;
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i != 0) {
            result += separator;
        }
        result += items[i];
    }
    return result;
}

} // namespace tinyfmt

#endif
