#include "Game/Actor/Behavior/behaviorAssassinBossBgmStop.h"

namespace uking::behavior {

AssassinBossBgmStop::AssassinBossBgmStop(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AssassinBossBgmStop::~AssassinBossBgmStop() = default;

bool AssassinBossBgmStop::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AssassinBossBgmStop::enter() {}

void AssassinBossBgmStop::calc() {}

void AssassinBossBgmStop::leave() {}

void AssassinBossBgmStop::loadParams() {}

}  // namespace uking::behavior
