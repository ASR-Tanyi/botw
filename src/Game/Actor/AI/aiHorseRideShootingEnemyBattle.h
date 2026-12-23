#pragma once

#include "Game/Actor/AI/aiShootingEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class HorseRideShootingEnemyBattle : public ShootingEnemyBattle {
    SEAD_RTTI_OVERRIDE(HorseRideShootingEnemyBattle, ShootingEnemyBattle)
public:
    explicit HorseRideShootingEnemyBattle(const InitArg& arg);
    ~HorseRideShootingEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0xc8
    const int* mTrackTime_s{};
    // static_param at offset 0xd0
    const int* mTrackTimeRand_s{};
    // static_param at offset 0xd8
    const int* mSlowTime_s{};
    // static_param at offset 0xe0
    const int* mSlowTimeRand_s{};
    ksys::Timer _e8;
    s32 _f4 = 0;
    s32 _f8 = 0;
    s32 _fc = 0;
    s32 _100 = 0;
};

}  // namespace uking::ai
