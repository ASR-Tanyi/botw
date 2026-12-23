#include "Game/Actor/Behavior/behaviorHorseAttackBehavior.h"

namespace uking::behavior {

HorseAttackBehavior::HorseAttackBehavior(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

HorseAttackBehavior::~HorseAttackBehavior() = default;

bool HorseAttackBehavior::init_(sead::Heap* heap) {
    return true;
}

void HorseAttackBehavior::enter() {
    _128 = 0;
}

// FIXME: implement
void HorseAttackBehavior::calc() {}

// FIXME: implement
void HorseAttackBehavior::leave() {}

void HorseAttackBehavior::loadParams() {
    getStaticParam(&mChargeAttackOffsetY_s, "ChargeAttackOffsetY");
    getStaticParam(&mIsRemovedAllAtkCollision_s, "IsRemovedAllAtkCollision");
    getStaticParam(&mAtkCollisionName_s, "AtkCollisionName");
}

}  // namespace uking::behavior
