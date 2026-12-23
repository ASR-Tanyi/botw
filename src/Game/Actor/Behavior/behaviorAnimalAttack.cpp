#include "Game/Actor/Behavior/behaviorAnimalAttack.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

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

void AnimalAttack::leave() {
    if (mBody)
        mBody->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
    uking::act::removeAtkBodyFromWorldByName(mActor, mAtkRigidName_s);
}

void AnimalAttack::loadParams() {
    getStaticParam(&mIsUseASEventAtCollision_s, "IsUseASEventAtCollision");
    getStaticParam(&mAtkRigidName_s, "AtkRigidName");
}

}  // namespace uking::behavior
