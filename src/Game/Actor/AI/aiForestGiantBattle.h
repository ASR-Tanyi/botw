#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ForestGiantBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(ForestGiantBattle, EnemyBattle)
public:
    explicit ForestGiantBattle(const InitArg& arg);
    ~ForestGiantBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool canAttack() override;
    bool isTargetInAttackAngle() override;
    void setAttackParams(ksys::act::ai::InlineParamPack* params) override;

    // static_param at offset 0x90
    const float* mForceAttackArea_s{};
};

}  // namespace uking::ai
