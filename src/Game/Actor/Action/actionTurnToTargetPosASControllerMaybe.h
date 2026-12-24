#pragma once

#include "Game/Actor/Action/actionTurnToTargetASController.h"

namespace uking::action {

/// Turns an actor to a position that is set by the action.
class TurnToTargetPosASControllerMaybe : public TurnToTargetASController {
    SEAD_RTTI_OVERRIDE(TurnToTargetPosASControllerMaybe, TurnToTargetASController)
public:
    explicit TurnToTargetPosASControllerMaybe(ksys::act::ai::ActionBase* action);

protected:
    void getTargetPos(sead::Vector3f* pos) override;

    sead::Vector3f mTargetPos = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(TurnToTargetPosASControllerMaybe, 0x68);

}  // namespace uking::action
