#pragma once

#include "Game/Actor/AI/aiEnemyVacuumBombSelectBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyVacuumBombSelect : public EnemyVacuumBombSelectBase {
    SEAD_RTTI_OVERRIDE(EnemyVacuumBombSelect, EnemyVacuumBombSelectBase)
public:
    explicit EnemyVacuumBombSelect(const InitArg& arg);
    ~EnemyVacuumBombSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    bool isVacuumTarget(ksys::act::BaseProcLink* link) override;
};

}  // namespace uking::ai
