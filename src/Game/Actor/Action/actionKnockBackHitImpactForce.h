#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::act {
class DamageManagerBase;
}

namespace uking::action {

class KnockBackHitImpactForce : public ActionEx {
    SEAD_RTTI_OVERRIDE(KnockBackHitImpactForce, ActionEx)
public:
    explicit KnockBackHitImpactForce(const InitArg& arg);

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool isImpactFinished();
    /// @param damage_mgr The damage manager of the actor
    virtual void calcImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                               act::DamageManagerBase* damage_mgr);
    virtual bool updateImpactDirOnHitMaybe(sead::Vector3f* dir, act::DamageManagerBase* damage_mgr);

    // static_param at offset 0x20
    const float* mVelReduce_s{};
    // static_param at offset 0x28
    const float* mHighSpeedY_s{};
    // static_param at offset 0x30
    const float* mVelReduceY_s{};
    // static_param at offset 0x38
    const float* mHitImpactForceSmallSwordS_s{};
    // static_param at offset 0x40
    const float* mHitImpactForceSmallSwordL_s{};
    // static_param at offset 0x48
    const float* mHitImpactForceLargeSwordS_s{};
    // static_param at offset 0x50
    const float* mHitImpactForceLargeSwordL_s{};
    // static_param at offset 0x58
    const float* mHitImpactForceSpearS_s{};
    // static_param at offset 0x60
    const float* mHitImpactForceSpearL_s{};
    ksys::VFRVec3f _68;
    s32 _8c{};
};

}  // namespace uking::action
