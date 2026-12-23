#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

PlayerAction::PlayerAction(const InitArg& arg) : ActionEx(arg) {}

void PlayerAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsChangeable = false;
    if (ksys::act::isInDemoMaybe(getPlayer())) {
        const bool is_squatting = getPlayer()->isSquatting();
        getPlayer()->resetActionFlags();
        getPlayer()->_ce8 = 0;
        if (is_squatting)
            getPlayer()->_cec.set(4);
    } else {
        getPlayer()->resetActionFlags();
        getPlayer()->_ce8 = 0;
    }
    act::setActorMaxFallSpeed60(getPlayer());
}

bool PlayerAction::checkASFinishedOrHoldEvent() {
    if (mActor->getASList()->isFinishedMaybe(0, 0)) {
        setFinished();
        return true;
    }
    if (mActor->getASList()->checkEvent(2, nullptr, 0, 0, &ksys::as::ASPlayer::checkHoldEventStart,
                                        true)) {
        getPlayer()->_cec.set(0x8000000);
        getPlayer()->_cec.set(0x10000000);
        mIsChangeable = true;
        return true;
    }
    return false;
}

void PlayerAction::leave_() {
    ActionEx::leave_();
}

void PlayerAction::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
