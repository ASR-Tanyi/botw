#include "Game/Actor/Player/Action/actionPlayerUnbindSheikPad.h"

namespace uking::action {

PlayerUnbindSheikPad::PlayerUnbindSheikPad(const InitArg& arg) : PlayerAction(arg) {}

PlayerUnbindSheikPad::~PlayerUnbindSheikPad() = default;

bool PlayerUnbindSheikPad::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerUnbindSheikPad::loadParams_() {}

bool PlayerUnbindSheikPad::oneShot_() {
    getPlayer()->_c44.reset(0x8000);
    return true;
}

}  // namespace uking::action
