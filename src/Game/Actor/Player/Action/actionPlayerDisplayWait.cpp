#include "Game/Actor/Player/Action/actionPlayerDisplayWait.h"

namespace uking::action {

PlayerDisplayWait::PlayerDisplayWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDisplayWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
    getPlayer()->switchToAnimSequenceMaybe("Wait", true, -1.0f);
    getPlayer()->stopMoving();
    getPlayer()->_17f8 = getPlayer()->_1cb0;
    getPlayer()->_17f0 = true;
    switch (getPlayer()->_17f8) {
    case 0x35:
        if (!getPlayer()->isWeaponEquippedImpl())
            setFinished();
        break;
    case 0x37:
        if (!getPlayer()->isBowEquippedImpl())
            setFinished();
        break;
    case 0x36:
        if (!getPlayer()->isShieldEquippedImpl())
            setFinished();
        break;
    }
}

void PlayerDisplayWait::leave_() {}

void PlayerDisplayWait::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
