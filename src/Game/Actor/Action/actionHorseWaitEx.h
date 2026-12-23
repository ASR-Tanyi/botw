#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Horse/Action/actionHorseWaitAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseWaitEx : public HorseWaitAction {
    SEAD_RTTI_OVERRIDE(HorseWaitEx, HorseWaitAction)
public:
    explicit HorseWaitEx(const InitArg& arg);
    ~HorseWaitEx() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x60
    const float* mKeepFrame_s{};
    s32 _68{};
    s32 _6c{};
    sead::Vector3f _70 = sead::Vector3f::zero;
};

}  // namespace uking::action
