#include "Game/Actor/Player/Action/actionPlayerUnequip.h"

namespace uking::action {

PlayerUnequip::PlayerUnequip(const InitArg& arg) : PlayerAction(arg) {}

PlayerUnequip::~PlayerUnequip() = default;

bool PlayerUnequip::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerUnequip::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerUnequip::leave_() {
    PlayerAction::leave_();
}

void PlayerUnequip::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    if (!getPlayer()->isPlayingWeaponOrItemEquipAS()) {
        if (getPlayer()->_c40.isOn(0x80)) {
            getPlayer()->_c40.reset(0x80);
            getPlayer()->resetPartialAnimSlotBonesMaybe();
        }
        setFinished();
    }
    if (getPlayer()->isRidingHorse())
        getPlayer()->sub_710086FAAC();
}

}  // namespace uking::action
