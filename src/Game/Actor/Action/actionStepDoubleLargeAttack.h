#pragma once

#include "Game/Actor/Action/actionStepDoubleAttack.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class StepDoubleLargeAttack : public StepDoubleAttack {
    SEAD_RTTI_OVERRIDE(StepDoubleLargeAttack, StepDoubleAttack)
public:
    explicit StepDoubleLargeAttack(const InitArg& arg);

protected:
protected:
    s32 getAttackAttr() const override { return 2; }
};

}  // namespace uking::action
