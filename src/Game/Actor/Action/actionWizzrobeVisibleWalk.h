#pragma once

#include "Game/Actor/Action/actionLevelFlyMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class WizzrobeVisibleWalk : public LevelFlyMove {
    SEAD_RTTI_OVERRIDE(WizzrobeVisibleWalk, LevelFlyMove)
public:
    explicit WizzrobeVisibleWalk(const InitArg& arg);
    ~WizzrobeVisibleWalk() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;

protected:
    void calc_() override;
    bool isWithinHorizontalFinRadius() const override;
    void getTargetPos(sead::Vector3f* pos) const override;
    void updateMoveSpeed(ksys::VFRValue* speed, const sead::Vector3f& front_dir,
                         const sead::Vector3f& target_dir, f32 max_speed) override;

    // static_param at offset 0x148
    const float* mAddTargetDist_s{};
    // static_param at offset 0x150
    const float* mFailMoveTimer_s{};
    // static_param at offset 0x158
    const bool* mIsCheckAnmSeqCancel_s{};
    // static_param at offset 0x160
    const bool* mIsNoBrake_s{};
    ksys::Timer mFailMoveTimer;
    f32 _174 = -1;
};

}  // namespace uking::action
