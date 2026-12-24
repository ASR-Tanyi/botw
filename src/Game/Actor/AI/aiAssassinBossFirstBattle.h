#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/AI/aiEnemyBattle.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinBossFirstBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(AssassinBossFirstBattle, EnemyBattle)
public:
    explicit AssassinBossFirstBattle(const InitArg& arg);
    ~AssassinBossFirstBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    bool isTargetInAttackAngle() override;
    bool isReadyToAttack() override;
    f32 getHorizontalDistanceToTarget() const;
    void notifyIronBalls(s32 a1, s32 a2);

    // static_param at offset 0x90
    const int* mIronBallNum_s{};
    // static_param at offset 0x98
    const float* mGuardAngle_s{};
    // static_param at offset 0xa0
    const float* mAttackInterseptDist_s{};
    // static_param at offset 0xa8
    sead::SafeString mIronBallKeyName_s{};
    sead::Buffer<act::MessageSenderBallOperateMaybe> mIronBallMessageSenders;
    s32 _c8 = 0;
    s32 _cc = 0;
    s32 _d0 = 0;
};

}  // namespace uking::ai
