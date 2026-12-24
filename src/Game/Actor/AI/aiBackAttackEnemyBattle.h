#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BackAttackEnemyBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(BackAttackEnemyBattle, EnemyBattle)
public:
    explicit BackAttackEnemyBattle(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    bool isBackAttackAllowed();
    bool isBehindTarget();
    void changeToBackAttack();

    // static_param at offset 0x90
    const float* mBackAttackAngle_s{};
    uking::act::IgnoreSmallHitDamageCallback _98;
};

}  // namespace uking::ai
