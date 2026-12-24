#pragma once

#include "Game/Actor/AI/aiEnemyBaseFindPlayer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class FlyingEnemyFindPlayer : public EnemyBaseFindPlayer {
    SEAD_RTTI_OVERRIDE(FlyingEnemyFindPlayer, EnemyBaseFindPlayer)
public:
    explicit FlyingEnemyFindPlayer(const InitArg& arg);
    ~FlyingEnemyFindPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    bool canAttackTarget() override;
    bool isTargetReachable(bool use_weapon_range) override;
    bool isNoticePosReachableMaybe() override;
    bool isOnImpassableGround() override { return false; }
    bool isLineOfSightClear(const sead::Vector3f& pos);
};

}  // namespace uking::ai
