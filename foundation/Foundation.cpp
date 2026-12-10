#include "Foundation.h"

#include <atomic>

namespace foundation {
namespace {

std::atomic<int> g_sharedCounter { 0 };

} // namespace

int bumpSharedCounter() {
    return g_sharedCounter.fetch_add(1) + 1;
}

int sharedCounter() {
    return g_sharedCounter.load();
}

} // namespace foundation
