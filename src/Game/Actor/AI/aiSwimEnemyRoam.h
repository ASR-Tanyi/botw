#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SwimEnemyRoam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SwimEnemyRoam, ksys::act::ai::Ai)
public:
    explicit SwimEnemyRoam(const InitArg& arg);
    ~SwimEnemyRoam() override;

    bool isChangeable() const override { return getCurrentChild()->isChangeable(); }
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mRoamRadius_s{};
    // static_param at offset 0x40
    const float* mRoamRatio_s{};
    // static_param at offset 0x48
    const float* mRoamXRadius_s{};
    // static_param at offset 0x50
    const float* mRoamZRadius_s{};
    sead::Vector3f mRoamPos{0, 0, 0};
    sead::Vector3f mCentralPos{0, 0, 0};
    f32 mRoamAngle = 0.0f;
    sead::Matrix34f mRoamMtx;
    ksys::Timer _a4{0, 0};
};

}  // namespace uking::ai
