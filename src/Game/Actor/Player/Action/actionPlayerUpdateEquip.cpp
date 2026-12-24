#include "Game/Actor/Player/Action/actionPlayerUpdateEquip.h"
#include "Game/Actor/actPlayerCreateMgr.h"

namespace uking::action {

PlayerUpdateEquip::PlayerUpdateEquip(const InitArg& arg) : PlayerAction(arg) {}

PlayerUpdateEquip::~PlayerUpdateEquip() = default;

bool PlayerUpdateEquip::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerUpdateEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->stopMoving();
}

void PlayerUpdateEquip::leave_() {}

void PlayerUpdateEquip::calc_() {
    getPlayer()->actionCommon();
    auto* mgr = act::CreatePlayerEquipActorMgr::instance();
    if (mgr && mgr->areAllWeaponActorsReady()) {
        getPlayer()->equipCreatedEquipmentActors();
        setFinished();
    }
}

}  // namespace uking::action
