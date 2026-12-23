#pragma once

#include "Game/Actor/Action/actionTeleportBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class TeleportForceApperPosition : public TeleportBase {
    SEAD_RTTI_OVERRIDE(TeleportForceApperPosition, TeleportBase)
public:
    explicit TeleportForceApperPosition(const InitArg& arg);
    ~TeleportForceApperPosition() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;

protected:
    void calc_() override;
    const sead::Vector3f& getTargetPos() const override;
    const sead::Vector3f& getTeleportPos() const override;
    s32 getWaitTimeRand() const override { return *mTimeRand_s; }

    // static_param at offset 0x78
    const int* mArriveAtTargetTimeOut_s{};
    // static_param at offset 0x80
    const float* mArriveAtTargetRange_s{};
    // static_param at offset 0x88
    const bool* mIsArriveAtTarget_s{};
    // static_param at offset 0x90
    sead::SafeString mHideEffectName_s{};
    // dynamic_param at offset 0xa0
    sead::Vector3f* mAppearPosition_d{};
    ksys::Timer mArriveTimer{0, 0};
    bool mIsWaitingForArrival = false;
};

}  // namespace uking::action
