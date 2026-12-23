#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class StopOnObj : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(StopOnObj, ksys::act::ai::Action)
public:
    explicit StopOnObj(const InitArg& arg);
    ~StopOnObj() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x28
    const float* mRotReduceRatio_s{};
    ksys::VFRValue _30;
    sead::Matrix33f mRotMtx;
    ksys::VFRValue _60;
    sead::Vector3f _6c;
    sead::Vector3f _78;
    sead::Vector3f _84{0, 0, 0};
    sead::Vector3f _90{0, 0, 0};
    f32 _9c = 0;
    sead::Vector3f _a0;
    ksys::act::CCAccessor mCCAccessor;
};

}  // namespace uking::action
