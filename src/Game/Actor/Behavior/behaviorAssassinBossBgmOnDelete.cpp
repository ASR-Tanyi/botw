#include "Game/Actor/Behavior/behaviorAssassinBossBgmOnDelete.h"

namespace uking::behavior {

AssassinBossBgmOnDelete::AssassinBossBgmOnDelete(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

AssassinBossBgmOnDelete::~AssassinBossBgmOnDelete() = default;

bool AssassinBossBgmOnDelete::init_(sead::Heap* heap) {
    return true;
}

void AssassinBossBgmOnDelete::enter() {}

void AssassinBossBgmOnDelete::calc() {}

// FIXME: implement
void AssassinBossBgmOnDelete::leave() {}

void AssassinBossBgmOnDelete::loadParams() {}

}  // namespace uking::behavior
