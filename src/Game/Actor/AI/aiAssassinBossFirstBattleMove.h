#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinBossFirstBattleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AssassinBossFirstBattleMove, ksys::act::ai::Ai)
public:
    explicit AssassinBossFirstBattleMove(const InitArg& arg);
    ~AssassinBossFirstBattleMove() override;

    bool isFailed() const override { return getCurrentChild()->isFailed(); }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void resolveAnchorPos();

    // static_param at offset 0x38
    const float* mDistXZ_s{};
    // static_param at offset 0x40
    const float* mCheckTargetDist_s{};
    // static_param at offset 0x48
    const float* mTooFarXZ_s{};
    // static_param at offset 0x50
    sead::SafeString mAnchorName_s{};
    f32 _60 = 0.0f;
    s32 _64 = 0;
    s32 _68 = 0;
    sead::Vector3f mAnchorPos;
};

}  // namespace uking::ai
