#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::ai {

class StoneShootEnemyBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(StoneShootEnemyBattle, EnemyBattle)
public:
    explicit StoneShootEnemyBattle(const InitArg& arg);
    ~StoneShootEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void setAttackParams(ksys::act::ai::InlineParamPack* params) override;
    bool isReadyToAttack() override;
    virtual void requestCreateShootActor(ksys::act::BaseProcHandle* handle,
                                         ksys::act::InstParamPack* params);
    void createShootActor();

    // static_param at offset 0x90
    sead::SafeString mShootItemName_s{};
    ksys::act::BaseProcHandle mStoneHandle;
};

}  // namespace uking::ai
