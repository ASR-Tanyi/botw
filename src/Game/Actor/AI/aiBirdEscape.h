#pragma once

#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::ai {

class BirdEscape : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BirdEscape, ksys::act::ai::Ai)
public:
    explicit BirdEscape(const InitArg& arg);
    ~BirdEscape() override;

    bool isChangeable() const override { return false; }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mForceEndTimer_s{};
    // static_param at offset 0x40
    const bool* mIsUseEscapeBefore_s{};
    // static_param at offset 0x48
    const bool* mIsUseEscapeEnd_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // map_unit_param at offset 0x58
    const bool* mIsLocatorCreate_m{};
    ksys::act::CCAccessor _60;
    act::SimpleTimer _68;
    s32 _6c = 0;
    s32 _70 = 0;
    bool _74 = false;
};

}  // namespace uking::ai
