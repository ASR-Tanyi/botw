#pragma once

#include "Game/Actor/Action/actionASController.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace ksys::act {
class Actor;
}

namespace ksys::as {
struct ASEventInfo;
}

namespace uking::action {

/// Makes an actor attack with a weapon while the animation has an attack event.
class AttackASController : public ASController {
    SEAD_RTTI_OVERRIDE(AttackASController, ASController)
public:
    explicit AttackASController(ksys::act::ai::ActionBase* action);

    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    void setAttackFlags(s32 flags) { mAttackFlags = flags; }

protected:
    virtual void loadWeaponIdxParam();
    virtual s32 getASSlot() { return 0; }
    /// @param dir The value of the attack event
    virtual void startAttackAS(s32 weapon_idx, f32 a2, const sead::SafeString& dir, bool a4);
    void startAttack(ksys::act::Actor* actor, s32 weapon_idx, s32 attack_flags, f32 a4,
                     const sead::SafeString& dir, f32 a6, const sead::BitFlag8* a7, s32 a8);
    virtual bool checkAttackStartASEvent(ksys::as::ASEventInfo* info);
    virtual bool checkAttackEndASEvent();

    const s32* mWeaponIdx_s{};
    const f32* mJustAvoidAngle_s{};
    const f32* mJustAvoidBackDist_s{};
    const f32* mJustAvoidSideDist_s{};
    const bool* mIsNoRodAttack_s{};
    const bool* mIsNoColRodAttack_s{};
    const bool* mIsIgnoreSmallHit_s{};
    const s32* mRodAttackDelayTime_s{};
    /// See ksys::phys::AttackSensorInfo.
    s32 mAttackFlags = 1;
    act::IgnoreSmallHitDamageCallback mDamageCallback;
    bool mHasAttacked = false;
    bool _89 = false;
};
KSYS_CHECK_SIZE_NX150(AttackASController, 0x90);

}  // namespace uking::action
