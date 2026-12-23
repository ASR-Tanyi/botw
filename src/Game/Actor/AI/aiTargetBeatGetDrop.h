#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiTargetBeatCheck.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class TargetBeatGetDrop : public TargetBeatCheck {
    SEAD_RTTI_OVERRIDE(TargetBeatGetDrop, TargetBeatCheck)
public:
    explicit TargetBeatGetDrop(const InitArg& arg);
    ~TargetBeatGetDrop() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mSearchDist_s{};
    ksys::act::BaseProcLink mDropActor;
    ksys::act::BaseProcLink _50;
    sead::Vector3f mDropPos;
    bool _6c = false;
};

}  // namespace uking::ai
