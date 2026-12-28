#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class SphereRigidBody;
}  // namespace ksys::phys

namespace ksys::act {

class Actor;

class AwarenessSourceUserTag : public phys::UserTag {
    SEAD_RTTI_OVERRIDE(AwarenessSourceUserTag, phys::UserTag)
public:
    explicit AwarenessSourceUserTag(Actor* actor) : mActor(actor), mSource(actor) {}

    Actor* mActor;
    sead::BitFlag8 mTypeMask;
    AwarenessSource mSource;
};
KSYS_CHECK_SIZE_NX150(AwarenessSourceUserTag, 0x70);

/// A sphere around an actor which other actors can become aware of.
class AITerror {
public:
    explicit AITerror(Actor* actor) : mUserTag(actor) {}
    virtual ~AITerror() { finalize(); }

    bool init(sead::Heap* heap);
    void finalize();
    bool removeFromWorld();

    void setLevel(const s32& type, f32 level, u32 layer_mask);
    void setRadius(f32 radius);
    f32 getRadius() const;
    void setOffset(const sead::Vector3f& offset) { mOffset = offset; }
    void resetLevels() {
        mUserTag.mTypeMask.makeAllZero();
        mUserTag.mSource.reset();
    }

    void update();

    bool registerTo(AwarenessSourceHolderBase* holder, AITerror* previous);
    void unregister();
    bool isRegistered() const;

    void setB0(u8 mask) { _b0.set(mask); }
    phys::SphereRigidBody* getBody() const { return mBody; }

private:
    friend class AwarenessSourceHolderBase;

    struct Links {
        void erase() {
            if (prev)
                prev->mLinks.next = next;
            if (next)
                next->mLinks.prev = prev;
            prev = nullptr;
            next = nullptr;
        }

        AITerror* prev = nullptr;
        AITerror* next = nullptr;
    };

    phys::SphereRigidBody* mBody = nullptr;
    AwarenessSourceUserTag mUserTag;
    AwarenessSourceHolderBase* mHolder = nullptr;
    sead::Vector3f mLocalOffset = sead::Vector3f::zero;
    sead::Vector3f mOffset = sead::Vector3f::zero;
    Links mLinks;
    sead::BitFlag8 _b0;
};
KSYS_CHECK_SIZE_NX150(AITerror, 0xb8);

}  // namespace ksys::act
