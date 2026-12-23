#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/actBoneRotationHandle.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class TurnGiantAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TurnGiantAttack, ksys::act::ai::Action)
public:
    explicit TurnGiantAttack(const InitArg& arg);
    ~TurnGiantAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateBoneAnchorOrDampVelocity();
    void bindBoneAndCalcLocalOffset();
    void turnAndMoveToBoneAnchor();

    // static_param at offset 0x20
    const float* mRotSpeed_s{};
    // static_param at offset 0x28
    const float* mStopSpeedRatio_s{};
    // static_param at offset 0x30
    const float* mStopRotSpeedRatio_s{};
    // static_param at offset 0x38
    sead::SafeString mRotBaseBoneName_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    sead::Vector3f mBoneAnchorPos;
    sead::Vector3f mBoneAnchorLocalOffset;
    sead::Matrix33f mRotMtx;
    f32 mCurrentRotSpeed{};
    act::BoneRotationHandle mBoneRotationHandle;
};

}  // namespace uking::action
