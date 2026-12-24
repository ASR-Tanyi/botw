#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionForkAttackWithWeaponOrWithout.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkNoWeaponAttackBase : public ForkAttackWithWeaponOrWithout {
    SEAD_RTTI_OVERRIDE(ForkNoWeaponAttackBase, ForkAttackWithWeaponOrWithout)
public:
    explicit ForkNoWeaponAttackBase(const InitArg& arg);
    ~ForkNoWeaponAttackBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void deactivateAttack();
    virtual s32 getAttackImpulse() const;
    virtual s32 getAttackDamage() const;
    virtual s32 getGuardBreakPower() const;
    virtual s32 getMinDamage() const { return 1; }
    void activateAttack(const sead::SafeString& at_dir);

    // static_param at offset 0x50
    const int* mAttackType_s{};
    // static_param at offset 0x58
    const float* mAttackPowerScale_s{};
    // static_param at offset 0x60
    const bool* mIsImpulseLarge_s{};
    // static_param at offset 0x68
    const bool* mIsUseAttackParam_s{};
    sead::SafeString _70{};
    sead::SafeString _80{};
    sead::SafeString _90{};
    // static_param at offset 0xa0
    sead::SafeString mChmName1_s{};
};

}  // namespace uking::action
