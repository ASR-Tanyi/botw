#pragma once

#include "Game/Actor/AI/aiEnemyNoticeSoundWithUI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeSoundSensitive : public EnemyNoticeSoundWithUI {
    SEAD_RTTI_OVERRIDE(EnemyNoticeSoundSensitive, EnemyNoticeSoundWithUI)
public:
    explicit EnemyNoticeSoundSensitive(const InitArg& arg);
    ~EnemyNoticeSoundSensitive() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    f32 mTimer = 0.0f;
    s32 mTimerMin = 0;
    s32 mTimerMax = 0;
};

}  // namespace uking::ai
