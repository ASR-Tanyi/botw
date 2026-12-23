#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RemainsWindBatteryRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsWindBatteryRoot, ksys::act::ai::Ai)
public:
    explicit RemainsWindBatteryRoot(const InitArg& arg);
    ~RemainsWindBatteryRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    s32 _38 = 3;
    f32 _3c = 0.0f;
    bool _40 = true;
    bool _41 = false;
    gsys::BoneAccessKeyEx _48;
    gsys::BoneAccessKeyEx _80;
    f32 _b8 = 0.0f;
    f32 _bc = 0.0f;
    sead::Vector3f _c0 = sead::Vector3f::zero;
    f32 _cc = 0.0f;
};

}  // namespace uking::ai
