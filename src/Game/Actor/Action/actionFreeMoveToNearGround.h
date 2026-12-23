#pragma once

#include "Game/Actor/Action/actionFreeMoveToTarget.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class FreeMoveToNearGround : public FreeMoveToTarget {
    SEAD_RTTI_OVERRIDE(FreeMoveToNearGround, FreeMoveToTarget)
public:
    explicit FreeMoveToNearGround(const InitArg& arg);
    ~FreeMoveToNearGround() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    f32 getMoveSpeed() override;
    bool getGroundContactDir(sead::Vector3f* dir) const;

    // static_param at offset 0xd0
    const float* mReduceSpeedRateWithWind_s{};
    // static_param at offset 0xd8
    const float* mWindVelocityLimit4Reduce_s{};
    ksys::Timer mTimer;
    ksys::VFRValue _ec;
    f32 mCurrentMoveSpeed{};
};

}  // namespace uking::action
