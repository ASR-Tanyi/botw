#pragma once

#include <xlink2/xlink2Handle.h>
#include "Game/Actor/Action/actionBeamMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::action {

class GuardianMiniBeamMove : public BeamMove {
    SEAD_RTTI_OVERRIDE(GuardianMiniBeamMove, BeamMove)
public:
    explicit GuardianMiniBeamMove(const InitArg& arg);
    ~GuardianMiniBeamMove() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    f32 getReflectSpeedScale() override;
    s32 getAttackAttr() override;

    // static_param at offset 0x70
    const float* mReboundDeccel_s{};
    ksys::xlink::Handles mXLinkHandles;
    s32 _98 = -1;
};

}  // namespace uking::action
