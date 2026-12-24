#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ShootingEnemyBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(ShootingEnemyBattle, EnemyBattle)
public:
    explicit ShootingEnemyBattle(const InitArg& arg);
    ~ShootingEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeToBattleAttack() override;
    bool canAttack() override;
    bool isTargetInAttackAngle() override;
    virtual bool isOutOfCameraView();
    void changeToOffScreenAttack();
    void calcOffScreenAttackOffset(sead::Vector3f* offset);

    // static_param at offset 0x90
    const int* mOutScreenAttackNum_s{};
    // static_param at offset 0x98
    const float* mOutScreenDist_s{};
    // static_param at offset 0xa0
    const float* mOutScrnAtkOffset_s{};
    // static_param at offset 0xa8
    const float* mOutScrnAtkOffsetY_s{};
    s32 mOutScreenAttackCount = 0;
    bool mIsInCameraView = false;
    sead::Vector3f mOutScreenAttackOffset;
};

}  // namespace uking::ai
