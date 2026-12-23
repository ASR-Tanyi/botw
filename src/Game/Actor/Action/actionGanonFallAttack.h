#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class GanonFallAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GanonFallAttack, ksys::act::ai::Action)
public:
    explicit GanonFallAttack(const InitArg& arg);
    ~GanonFallAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const bool* mIsEmitShockWave_s{};
    // dynamic_param at offset 0x28
    sead::Vector3f* mTargetPos_d{};
    bool _30{};
    bool _31{};
    f32 _34;
    f32 _38;
    f32 _3c;
    ksys::VFRValue _40;
    sead::Matrix33f _4c;
    ksys::act::BaseProcHandle _70;
};

}  // namespace uking::action
