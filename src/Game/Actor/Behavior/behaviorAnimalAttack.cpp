#include "Game/Actor/Behavior/behaviorAnimalAttack.h"

namespace uking::behavior {

AnimalAttack::AnimalAttack(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AnimalAttack::~AnimalAttack() = default;

bool AnimalAttack::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AnimalAttack::enter() {}

void AnimalAttack::calc() {
    if (*mIsUseASEventAtCollision_s)
        updateAttackBodyByASEvent();
}

// FIXME: implement
void AnimalAttack::updateAttackBodyByASEvent() {}

// FIXME: implement
void AnimalAttack::leave() {}

void AnimalAttack::loadParams() {
    getStaticParam(&mIsUseASEventAtCollision_s, "IsUseASEventAtCollision");
    getStaticParam(&mAtkRigidName_s, "AtkRigidName");
}

}  // namespace uking::behavior
