#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class GanonThrowFireBall : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GanonThrowFireBall, ksys::act::ai::Action)
public:
    explicit GanonThrowFireBall(const InitArg& arg);
    ~GanonThrowFireBall() override;

    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual const sead::SafeString& getBallActorName(s32 idx) const;
    virtual void getBallSpawnOffset(sead::Vector3f* offset, s32 idx) const;
    void throwBall(s32 idx);
    void placePartsActorAtWeaponL(s32 idx);

    // static_param at offset 0x20
    const float* mInitVelocity_s{};
    // static_param at offset 0x28
    const float* mFireBallScale_s{};
    // static_param at offset 0x30
    const float* mBallAppearOffset_s{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x48
    sead::SafeString mThrowPartsName_d{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x60
    ksys::act::BaseProcLink* mTargetActor_d{};
    sead::Vector3f _68;
    sead::Vector3f _74;
    ksys::act::BaseProcLink _80;
    s32 _90{};
    sead::FixedSafeString<32> _98;
};

}  // namespace uking::action
