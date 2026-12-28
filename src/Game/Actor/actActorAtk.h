#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actAttackHitList.h"
#include "Game/Actor/actSensorAttackHitList.h"
#include "KingSystem/ActorSystem/actActorAtkBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
}  // namespace ksys::phys

namespace uking::act {

class AtkSensor;
class TgtHitFilter;
class TgtSensor;

// FIXME: figure out what this is
class ActorAtk_UnknownBase2 {
public:
    virtual ~ActorAtk_UnknownBase2() = default;
};

/// Manages the attack and the target sensors of an actor.
// TODO: incomplete
class ActorAtk : public ksys::act::ActorAtkBase, public ActorAtk_UnknownBase2 {
    SEAD_RTTI_OVERRIDE(ActorAtk, ksys::act::ActorAtkBase)
public:
    explicit ActorAtk(ksys::act::Actor* actor);
    ~ActorAtk() override = default;

    bool init(sead::Heap* heap) override;
    void resetMaybe() override;
    void free() override;
    void updateTgtBodyLayerByASHoldEvent() override;
    void m8() override {}
    void collectAttackHits() override;
    bool hasSensorAttackInfo() override { return mSensorAttackHits && mSensorAttackHits->num > 0; }
    bool hasAttackInfo() override { return mAttackHits && mAttackHits->num > 0; }
    /// @return true
    virtual bool resetHits();
    virtual void resetHits2();

    s32 getNumAttackInfo() const;
    s32 getNumSensorAttackInfo() const;
    /// Returns a dummy object if there is no such hit.
    AttackInfo* getAttackInfo(s32 idx) const;
    /// Returns a dummy object if there is no such hit.
    SensorAttackInfo* getSensorAttackInfo(s32 idx) const;
    void copyAttackInfosFrom(ActorAtk& other);

    void addTgtHitFilter(TgtHitFilter* filter);
    void removeTgtHitFilter(TgtHitFilter* filter);

    // 0x000000710079e300
    bool hasHitHistoryActor(ksys::act::Actor* actor);

    AtkSensor* getAtkSensor() const { return mAtkSensor; }
    TgtSensor* getTgtSensor() const { return mTgtSensor; }

    void setAtIgnoreObstacle(bool ignore) { setFlag(1, ignore); }
    void setTgIgnoreObstacle(bool ignore) { setFlag(2, ignore); }
    bool isAtIgnoreObstacle() const { return mFlags.isOn(1); }
    bool isTgIgnoreObstacle() const { return mFlags.isOn(2); }

    // 0x000000710079e088
    static ActorAtk* makeForActor(ksys::act::Actor* actor, sead::Heap* heap);

private:
    void setFlag(u8 flag, bool on) {
        mFlags = on ? mFlags.getDirect() | flag : mFlags.getDirect() & ~flag;
    }

    /* 0x18 */ AttackHitList* mAttackHits = nullptr;
    /* 0x20 */ sead::Buffer<ksys::phys::ContactPointInfo*> mAtkContactPointInfos;
    /* 0x30 */ sead::Buffer<ksys::phys::CollisionInfo*> mAtkCollisionInfos;
    /* 0x40 */ AtkSensor* mAtkSensor = nullptr;
    /* 0x48 */ SensorAttackHitList* mSensorAttackHits = nullptr;
    /* 0x50 */ sead::Buffer<ksys::phys::ContactPointInfo*> mTgtContactPointInfos;
    /* 0x60 */ sead::Buffer<ksys::phys::CollisionInfo*> mTgtCollisionInfos;
    /* 0x70 */ TgtSensor* mTgtSensor = nullptr;
    /* 0x78 */ sead::BitFlag8 mFlags;
};
KSYS_CHECK_SIZE_NX150(ActorAtk, 0x80);

}  // namespace uking::act
