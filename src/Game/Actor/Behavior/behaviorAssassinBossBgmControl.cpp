#include "Game/Actor/Behavior/behaviorAssassinBossBgmControl.h"

namespace uking::behavior {

AssassinBossBgmControl::AssassinBossBgmControl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AssassinBossBgmControl::~AssassinBossBgmControl() = default;

bool AssassinBossBgmControl::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AssassinBossBgmControl::enter() {}

void AssassinBossBgmControl::calc() {}

void AssassinBossBgmControl::leave() {}

void AssassinBossBgmControl::loadParams() {}

}  // namespace uking::behavior
