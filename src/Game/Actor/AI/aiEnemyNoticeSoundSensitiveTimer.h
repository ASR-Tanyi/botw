#pragma once

#include "Game/Actor/AI/aiEnemyNoticeSoundSensitive.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeSoundSensitiveTimer : public EnemyNoticeSoundSensitive {
    SEAD_RTTI_OVERRIDE(EnemyNoticeSoundSensitiveTimer, EnemyNoticeSoundSensitive)
public:
    explicit EnemyNoticeSoundSensitiveTimer(const InitArg& arg);
    ~EnemyNoticeSoundSensitiveTimer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;
    void calc_() override;

protected:
    void onSoundDetected() override;

    // static_param at offset 0x70
    const int* mTimer_s{};
    act::SimpleTimer mActionTimer;
};

}  // namespace uking::ai
