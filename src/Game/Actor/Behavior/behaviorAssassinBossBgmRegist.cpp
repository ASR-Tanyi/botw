#include "Game/Actor/Behavior/behaviorAssassinBossBgmRegist.h"

namespace uking::behavior {

AssassinBossBgmRegist::AssassinBossBgmRegist(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AssassinBossBgmRegist::~AssassinBossBgmRegist() = default;

bool AssassinBossBgmRegist::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AssassinBossBgmRegist::enter() {}

void AssassinBossBgmRegist::calc() {}

void AssassinBossBgmRegist::leave() {}

void AssassinBossBgmRegist::loadParams() {}

}  // namespace uking::behavior
