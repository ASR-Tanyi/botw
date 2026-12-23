#pragma once

#include "Game/Actor/Action/actionBalloonBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class BalloonRopeBase : public BalloonBase {
    SEAD_RTTI_OVERRIDE(BalloonRopeBase, BalloonBase)
public:
    explicit BalloonRopeBase(const InitArg& arg);
    ~BalloonRopeBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    f32 getWindSpeedY() override;
    f32 chaseRiseSpeed(f32 speed, f32 target_speed, f32 step) override;

    // static_param at offset 0xf0
    const float* mConnectReleaseTimer_s{};
    // static_param at offset 0xf8
    const float* mClampWindForceScale_s{};
    // static_param at offset 0x100
    const float* mReduceVel_s{};
    // dynamic_param at offset 0x108
    sead::SafeString mConnectRigidName_d{};
    // dynamic_param at offset 0x118
    sead::Vector3f* mConnectRigidOffset_d{};
    // dynamic_param at offset 0x120
    ksys::act::BaseProcHandle** mRopeActorHandle_d{};
    ksys::Timer mTimer;
};

}  // namespace uking::action
