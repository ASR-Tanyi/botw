#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionGetUpBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GetUpLinear : public GetUpBase {
    SEAD_RTTI_OVERRIDE(GetUpLinear, GetUpBase)
public:
    explicit GetUpLinear(const InitArg& arg);
    ~GetUpLinear() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void applyRootOffsetVelocity(ksys::phys::CharacterController* controller) override;
    bool checkGetUpStart() override;
    bool rotateToUpright() override;

    // static_param at offset 0x148
    const sead::Vector3f* mRotCenterPos_s{};
    f32 _150{};
    sead::Vector3f _154;
};

}  // namespace uking::action
