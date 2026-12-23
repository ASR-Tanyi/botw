#include "Game/Actor/Behavior/behaviorBossBgmDamaged.h"

namespace uking::behavior {

BossBgmDamaged::BossBgmDamaged(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

BossBgmDamaged::~BossBgmDamaged() = default;

bool BossBgmDamaged::init_(sead::Heap* heap) {
    return true;
}

void BossBgmDamaged::enter() {}

// FIXME: implement
void BossBgmDamaged::calc() {}

void BossBgmDamaged::leave() {}

void BossBgmDamaged::loadParams() {
    getStaticParam(&mDieType_s, "DieType");
}

}  // namespace uking::behavior
