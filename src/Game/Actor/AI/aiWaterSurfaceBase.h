#pragma once

#include <math/seadVector.h>
#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class Shape;
}  // namespace aal

namespace uking::ai {

class WaterSurfaceBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WaterSurfaceBase, ksys::act::ai::Ai)
public:
    explicit WaterSurfaceBase(const InitArg& arg);
    ~WaterSurfaceBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // map_unit_param at offset 0x38
    const float* mFlowSpeedFactor_m{};
    aal::Shape* mSoundShape = nullptr;
    xlink2::Handle mWaitSoundHandle;
    xlink2::Handle mMoveSoundHandle;
    sead::Vector3f mPos = sead::Vector3f::zero;
};

}  // namespace uking::ai
