#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LandOnCeil : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LandOnCeil, ksys::act::ai::Action)
public:
    explicit LandOnCeil(const InitArg& arg);
    ~LandOnCeil() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mRotRatio_s{};
    // static_param at offset 0x28
    const float* mGravityScale_s{};
    // map_unit_param at offset 0x30
    const bool* mIsCreateOnFace_m{};
    sead::Vector3f _38;
    sead::Vector3f _44;
    sead::Vector3f _50;
    sead::Matrix33f mRotMtx;
    sead::Vector3f mSavedGravity;
    s32 _8c = 0;
    f32 mSavedGravityFactor = 1.0f;
};

}  // namespace uking::action
