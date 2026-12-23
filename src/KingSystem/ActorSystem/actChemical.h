#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

// TODO: incomplete
class Chemical {
public:
    virtual ~Chemical();

    s32 getNumObjects() const { return mObjects.size() + mNumExtraObjects; }

    /// Checks the state of every object that has rigid attribute 4.
    // TODO: figure out what the attribute and the state are. The name is a guess based on
    // uking::act::isActorDeadOrDying.
    bool isBurntOutMaybe();

private:
    // TODO: chm::Object
    struct Object {
        u8 _0[0x2d8];
    };
    KSYS_CHECK_SIZE_NX150(Object, 0x2d8);

    sead::CriticalSection mCS;
    u8 _48[0x10];
    sead::Buffer<Object> mObjects;
    u8 _68[0x8];
    sead::Buffer<Object> mExtraObjects;
    s32 mNumExtraObjects;
};

}  // namespace ksys::act
