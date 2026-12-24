#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelArrowBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(LynelArrowBattle, EnemyBattle)
public:
    explicit LynelArrowBattle(const InitArg& arg);
    ~LynelArrowBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;

protected:
    void changeToBattlePrepare() override;
    void changeToBattleAttack() override;
    bool isReadyToAttack() override;

    // static_param at offset 0x90
    const int* mWeaponIdx_s{};
    // static_param at offset 0x98
    const int* mAttackCount_s{};
    // static_param at offset 0xa0
    sead::SafeString mFrontCheckBoneName_s{};
    // static_param at offset 0xb0
    const sead::Vector3f* mFrontDirFromBone_s{};
    s32 mRemainingAttackCount = 0;
};

}  // namespace uking::ai
