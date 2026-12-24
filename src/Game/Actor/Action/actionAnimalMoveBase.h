#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AnimalMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AnimalMoveBase, ksys::act::ai::Action)
public:
    explicit AnimalMoveBase(const InitArg& arg);
    ~AnimalMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool isMoveDirClear(const sead::Vector3f& dir, f32 speed);
    virtual bool isGoalReached(f32 distance) { return false; }

    // static_param at offset 0x20
    const int* mMinUseGear_s{};
    // static_param at offset 0x28
    const int* mMaxUseGear_s{};
    // static_param at offset 0x30
    const int* mUseGearType_s{};
    // static_param at offset 0x38
    const int* mMinGearAtAutoGearDown_s{};
    // static_param at offset 0x40
    const float* mGoalDistanceTolerance_s{};
    // static_param at offset 0x48
    const bool* mCanUseHorseGearInput_s{};
    // static_param at offset 0x50
    const bool* mIsAutoGearDownEnabled_s{};
    // static_param at offset 0x58
    const bool* mHasToDecelerateNearGoal_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    s32 _68 = 1;
};

}  // namespace uking::action
