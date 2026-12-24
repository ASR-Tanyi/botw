#include "Game/Actor/Player/Action/actionPlayerLookAtTheFront.h"

namespace uking::action {

PlayerLookAtTheFront::PlayerLookAtTheFront(const InitArg& arg) : PlayerAction(arg) {}

PlayerLookAtTheFront::~PlayerLookAtTheFront() = default;

bool PlayerLookAtTheFront::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerLookAtTheFront::loadParams_() {
    getDynamicParam(&mIsValid_d, "IsValid");
}

bool PlayerLookAtTheFront::oneShot_() {
    getPlayer()->setLookAtTarget(*mIsValid_d, 0, sead::Vector3f::zero, nullptr,
                                 sead::Vector3f::zero);
    return true;
}

}  // namespace uking::action
