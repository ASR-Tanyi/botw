#include "Game/Actor/Action/actionForkTurnASHold.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

ForkTurnASHold::ForkTurnASHold(const InitArg& arg) : ForkAlwaysTurn(arg) {}

ForkTurnASHold::~ForkTurnASHold() = default;

void ForkTurnASHold::calc_() {
    ForkAlwaysTurn::calc_();
}

bool ForkTurnASHold::isRotationApplied() {
    return ai::checkASHoldEventActive(mActor, 0x29, nullptr, 0, 0);
}

}  // namespace uking::action
