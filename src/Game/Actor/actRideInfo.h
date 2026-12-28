#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class NavMeshCharacter;
}

namespace uking::act {

/// Information about the animal or vehicle that an actor is riding.
// TODO: incomplete
class RideInfo {
    SEAD_RTTI_BASE(RideInfo)
public:
    virtual ~RideInfo();

    ksys::act::BaseProcLink& getMountLink() { return mMountLink; }
    bool isRidingMaybe() const { return mFlags.isOnBit(0); }
    ksys::act::Actor* getMountActor() const {
        if (mMountLink.isAccessingSpecifiedProcUnsafe(mActor))
            return nullptr;
        return sead::DynamicCast<ksys::act::Actor>(mMountLink.getProc(nullptr, mActor));
    }

    /* 0x08 */ ksys::act::Actor* mActor;
    /* 0x10 */ void* _10;
    /* 0x18 */ ksys::act::BaseProcLink mMountLink;
    /* 0x28 */ ksys::phys::NavMeshCharacter* mNavMeshCharacter;
    /* 0x30 */ sead::BitFlag8 mFlags;
};

}  // namespace uking::act
