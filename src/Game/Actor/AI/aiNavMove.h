#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NavMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NavMove, ksys::act::ai::Ai)
public:
    explicit NavMove(const InitArg& arg);
    ~NavMove() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mReachTargetArea_s{};
    // static_param at offset 0x48
    const float* mTurnStartAng_s{};
    void* _50 = nullptr;
    sead::Vector3f mMovePos{0, 0, 0};
};

}  // namespace uking::ai
