#pragma once

#include <atomic>
#include <basis/seadTypes.h>
#include <thread/seadAtomic.h>

namespace ksys::util {

/// A lock that never gives up the CPU. Unlike sead::SpinLock, it is not recursive.
class SpinLock {
public:
    void lock() {
        while (mLocked == 1) {
        }
        while (!mLocked.compareExchange(0, 1)) {
        }
    }

    void unlock() {
        std::atomic_thread_fence(std::memory_order_seq_cst);
        while (!mLocked.compareExchange(1, 0)) {
        }
    }

private:
    sead::Atomic<s32> mLocked = 0;
};

}  // namespace ksys::util
