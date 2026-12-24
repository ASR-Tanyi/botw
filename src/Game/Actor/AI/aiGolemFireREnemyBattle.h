#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class GolemFireREnemyBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(GolemFireREnemyBattle, EnemyBattle)
public:
    explicit GolemFireREnemyBattle(const InitArg& arg);
    ~GolemFireREnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    bool shouldWaitBeforeAttack() override;

    // static_param at offset 0x90
    const float* mPlayerRecoverFromFallFrames_s{};
    ksys::Timer mPlayerRecoverFromFallTimer{0, 0};
};

}  // namespace uking::ai
