#pragma once

#include <basis/seadTypes.h>
#include <thread/seadAtomic.h>
#include <thread/seadEvent.h>

namespace ksys::phys {

/// Counts the users of a nav mesh. The event is signaled when nobody uses the nav mesh anymore.
class NavMeshRefCounter {
public:
    void addRef() {
        u32 count = mCount.load();
        while (count <= 0xff) {
            if (mCount.compareExchange(count, count + 1)) {
                if (count == 0)
                    mEvent.resetSignal();
                break;
            }
            count = mCount.load();
        }
    }

    void release() {
        if (mCount.decrement() == 1)
            mEvent.setSignal();
    }

private:
    sead::Event mEvent;
    sead::Atomic<u32> mCount;
};

/// A reference to a face of a nav mesh.
// TODO: incomplete
class NavMeshFace {
public:
    NavMeshFace();
    NavMeshFace(void* a1, u32 face_key, NavMeshRefCounter* ref_counter);
    ~NavMeshFace();
    NavMeshFace& operator=(const NavMeshFace& other);

    bool isValid() const;
    // 0x0000007100f7eee4
    s32 getMaterial() const;

private:
    static constexpr u32 cInvalidFaceKey = 0xffffffff;

    void* _0 = nullptr;
    u32 mFaceKey = cInvalidFaceKey;
    NavMeshRefCounter* mRefCounter = nullptr;
};

}  // namespace ksys::phys
