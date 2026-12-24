#include "Game/Actor/Action/actionTurnToTargetPosASControllerMaybe.h"

namespace uking::action {

TurnToTargetPosASControllerMaybe::TurnToTargetPosASControllerMaybe(
    ksys::act::ai::ActionBase* action)
    : TurnToTargetASController(action) {}

void TurnToTargetPosASControllerMaybe::getTargetPos(sead::Vector3f* pos) {
    *pos = mTargetPos;
}

}  // namespace uking::action
