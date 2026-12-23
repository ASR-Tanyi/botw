#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BeamMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BeamMove, ksys::act::ai::Action)
public:
    explicit BeamMove(const InitArg& arg);
    ~BeamMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mAtMinDamage_s{};
    // static_param at offset 0x28
    const int* mShieldDamage_s{};
    // static_param at offset 0x30
    const float* mForceExplodeFrame_s{};
    // aitree_variable at offset 0x38
    bool* mIsReflectThrownBullet_a{};
    sead::Vector3f _40 = sead::Vector3f::ez;
    f32 _4c{};
    void* _50{};
    void* _58{};
    void* _60{};
    bool _68{};
    bool _69{};
    bool _6a{};
    bool _6b{};
    s32 _6c{};
};

}  // namespace uking::action
