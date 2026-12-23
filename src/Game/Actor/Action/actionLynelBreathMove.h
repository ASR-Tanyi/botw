#pragma once

#include <math/seadVector.h>
#include "Game/Actor/actRefPosVibrateCheck.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LynelBreathMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LynelBreathMove, ksys::act::ai::Action)
public:
    explicit LynelBreathMove(const InitArg& arg);
    ~LynelBreathMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    sead::Vector3f mVelocity;
    act::RefPosVibrateCheck mVibrateCheck;
    bool _d0 = true;
};

}  // namespace uking::action
