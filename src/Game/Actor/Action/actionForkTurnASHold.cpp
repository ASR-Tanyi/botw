#include "Game/Actor/Action/actionForkTurnASHold.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

ForkTurnASHold::ForkTurnASHold(const InitArg& arg) : ForkAlwaysTurn(arg) {}

ForkTurnASHold::~ForkTurnASHold() = default;

void ForkTurnASHold::calc_() {
    ForkAlwaysTurn::calc_();
    if (isRotationApplied())
        return;
    act::reduceAngularVelocityByRatio(mActor, 0.0f);
}

bool ForkTurnASHold::isRotationApplied() {
    return ai::checkASHoldEventActive(mActor, 0x29, nullptr, 0, 0);
}

}  // namespace uking::action
