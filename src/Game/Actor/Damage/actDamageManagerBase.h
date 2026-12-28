#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadExpHeap.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace ksys {
class Message;
}  // namespace ksys

namespace ksys::act {
class Actor;
class ActorParam;
}  // namespace ksys::act

namespace ksys::phys {
class MaterialMask;
}

namespace uking::act {

struct StatusDamage;

// FIXME: Unknown base 2. Helper functions maybe? Might also contain some of the fields from
// DamageManagerBase.
class DamageManagerBase_UnknownBase2 {
public:
    virtual ~DamageManagerBase_UnknownBase2() = default;
};

class DamageManagerBase : public ksys::act::IDamageManager, public DamageManagerBase_UnknownBase2 {
public:
    explicit DamageManagerBase(ksys::act::Actor* actor);
    ~DamageManagerBase() override = default;

    SEAD_RTTI_OVERRIDE(DamageManagerBase, ksys::act::IDamageManager)

    u32 getDamage() override;
    s32 getField48() override { return mField_48; }
    s32 getMinDmg() override { return mMinDmg; }
    s32 getField50() override { return mField_50; }
    s32 getField54() override { return mField_54; }
    bool checkDamageFlags(s32 flag) override { return false; }
    sead::BitFlag32 getFlags2() override { return mFlags2; }
    f32 getStasisBlowPowerRatio() override { return 0.0f; }
    bool getStasisBlowVelocity(sead::Vector3f* velocity) override { return false; }
    bool applyDamage(s32& life) override;
    bool handleMessage(const ksys::Message&) override { return false; }
    void accumulateStasisBlowVelocity() override {}
    s32 getNumCallbacks() override;
    bool initCallbacks(sead::Heap* heap) override;
    void resetDamage() override;

    virtual void preDelete2() {}
    virtual void calcDamage() {}
    virtual bool allocStruct20(sead::Heap* heap);
    virtual void preDelete1();
    virtual s64 m25() { return 0; }
    virtual s64 m26() { return 0; }
    virtual bool getPosition(sead::Vector3f* pos) { return false; }
    virtual bool getDamageDir(sead::Vector3f* dir) { return false; }

    /// Gets the horizontal direction from the attacker to the actor.
    virtual bool getDamageDirNormalized(sead::Vector3f* dir);
    // 0x00000071006e029c
    virtual bool getDamageDirection(sead::Vector3f* dir);

    virtual bool getHitDirection(sead::Vector3f* dir) { return false; }
    virtual s32 getDamageImpulse(sead::Vector3f* impulse) { return 0; }
    virtual const ksys::phys::MaterialMask* getAttackOtherMaterialMask() { return nullptr; }
    virtual s64 tgSensorMaterialOnHitMaybe() { return 0; }
    virtual bool getAttackSourceMtx(sead::Matrix34f* mtx) { return false; }

    // FIXME: incomplete. Return dummy Base Proc Link
    virtual ksys::act::BaseProcLink* getAttacker();

    // FIXME: incomplete. Same as getAttacker, but return different Actor ProcLink I assume.
    virtual ksys::act::BaseProcLink* getDamageSourceProcLink();

    virtual s32 isDamageSourceObjectMaybe() { return 0; }

    virtual bool isSlowTime();

    virtual s32 getAttackDirType(s32* type) { return 0; }
    virtual bool getAttackInfoFlagFC() { return false; }
    virtual s32 isDamageItemFlagCheckDisabled() { return 0; }
    virtual void applyAttackInfoStateChangeDamage() {}
    virtual bool canTakeDamage();
    virtual void applyRequestedDamage(const StatusDamage& damage) {}
    virtual void handleDamageForPlayer(u32* a2, u32* a3, u32* a4, u32* a5, u32* a6);
    virtual bool addDamage(s64 a2, s32 damage, s32 df48, s32 minDmg, s32 f50, s32 f54, s32 f40);
    virtual void onApplyDamage() {}

    virtual s32 getDamageFromTypeIndex(s32 damageTypeMaybe);

    void setOwnedByPlayer(bool owned) { mIsOwnedByPlayer = owned; }
    void resetDamageInfo();
    s64 calcMaybe();
    // 0x00000071006e11f4
    bool checkDamageFlag16AtLevel(s32 level);
    // 0x00000071006e1050
    bool checkDamageFlag4AtLevel(s32 level);
    // 0x00000071006ee2b0
    bool sub_71006EE2B0() const;
    s32 getField40() const { return mField_40; }

    inline void tryBuffDamage(s32& damage);
    inline void tryApplyDamageRecovery(s32& damage);

protected:
    s32 mField_40 = 0;
    s32 mDamage = 0;
    s32 mField_48 = 0;
    s32 mMinDmg = 0;
    s32 mField_50 = -1;
    s32 mField_54 = -1;
    s32 mFlags2 = 0;
    s32 mDamageType = 0;
    s32 mDamageReactionTableStuff = -1;
    u8 mField_64 = 0;
    bool mIsOwnedByPlayer;
};
KSYS_CHECK_SIZE_NX150(DamageManagerBase, 0x68);

}  // namespace uking::act
