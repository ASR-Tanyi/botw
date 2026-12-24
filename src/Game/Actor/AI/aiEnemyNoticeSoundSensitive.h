#pragma once

#include "Game/Actor/AI/aiEnemyNoticeSoundWithUI.h"
#include "Game/Actor/actTimer.h"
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
    void calc_() override;

protected:
    virtual void onSoundDetected();
    bool isSilent() const;

    act::RandomTimer mTimer;
};

}  // namespace uking::ai
