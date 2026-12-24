#include "Game/Actor/Player/Action/actionPlayerWeaponThrow.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerWeaponThrow::PlayerWeaponThrow(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWeaponThrow::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool is_squatting = getPlayer()->_cec.isOn(4);
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
    getPlayer()->_cf0.set(0x40000000);
    if (is_squatting) {
        getPlayer()->switchToAnimSequenceMaybe("WeaponThrow", true, -1.0f);
        getPlayer()->_cec.set(4);
        getPlayer()->stopMoving();
    } else if (getPlayer()->isSurfingOnGround()) {
        getPlayer()->switchToAnimSequenceMaybe("WeaponThrow", true, -1.0f);
        getPlayer()->stopMoving();
    } else {
        getPlayer()->playUpperBodyAS("WeaponThrow", false, -1.0f);
        getPlayer()->_cec.set(2);
    }
}

void PlayerWeaponThrow::leave_() {
    getPlayer()->_c44.reset(0x100);
    if (getPlayer()->getASList()->getCurrentASName(1, 1) == "WeaponThrow")
        getPlayer()->stopUpperBodyAS(true);
}

void PlayerWeaponThrow::loadParams_() {
    getStaticParam(&mThrowSpeedY_s, "ThrowSpeedY");
    getStaticParam(&mThrowSpeedF_s, "ThrowSpeedF");
    getStaticParam(&mSquatThrowSpeedF_s, "SquatThrowSpeedF");
}

void PlayerWeaponThrow::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
