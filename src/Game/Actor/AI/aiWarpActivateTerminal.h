#pragma once

#include "Game/Actor/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WarpActivateTerminal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WarpActivateTerminal, ksys::act::ai::Ai)
public:
    explicit WarpActivateTerminal(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;
    // 0x00000071005eabf4
    bool isBlockedByRemainsRotation() const;
    /// Returns the angle between the terminal and the vertical axis (in radians).
    f32 getAngleFromVertical() const;

protected:
    // static_param at offset 0x38
    const float* mDoLimitAngle_s{};
    // static_param at offset 0x40
    const bool* mIsAbleToReboot_s{};
    // static_param at offset 0x48
    const bool* mIsCheckLimit_s{};
    // static_param at offset 0x50
    const bool* mIsRejectMsgForRemains_s{};
    // map_unit_param at offset 0x58
    const int* mRemainsTerminalType_m{};
    // map_unit_param at offset 0x60
    const int* mRemainsTerminalIndex_m{};
    act::AttentionBinder _68{0x1800029};
    bool _a8 = false;
};

}  // namespace uking::ai
