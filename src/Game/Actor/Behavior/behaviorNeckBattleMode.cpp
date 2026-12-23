#include "Game/Actor/Behavior/behaviorNeckBattleMode.h"

namespace uking::behavior {

NeckBattleMode::NeckBattleMode(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

NeckBattleMode::~NeckBattleMode() = default;

bool NeckBattleMode::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void NeckBattleMode::enter() {}

void NeckBattleMode::calc() {}

// FIXME: implement
void NeckBattleMode::leave() {}

void NeckBattleMode::loadParams() {}

}  // namespace uking::behavior
