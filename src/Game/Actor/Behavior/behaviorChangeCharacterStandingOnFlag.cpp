#include "Game/Actor/Behavior/behaviorChangeCharacterStandingOnFlag.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::behavior {

ChangeCharacterStandingOnFlag::ChangeCharacterStandingOnFlag(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ChangeCharacterStandingOnFlag::~ChangeCharacterStandingOnFlag() = default;

bool ChangeCharacterStandingOnFlag::init_(sead::Heap* heap) {
    return true;
}

void ChangeCharacterStandingOnFlag::enter() {}

void ChangeCharacterStandingOnFlag::calc() {
    auto* body = mActor->getMainBody();
    if (body && mActor->getScale().x < *mChangeScaleLimit_s)
        body->setNoCharStandingOn(!*mSetValue_s);
}

void ChangeCharacterStandingOnFlag::leave() {}

void ChangeCharacterStandingOnFlag::loadParams() {
    getStaticParam(&mChangeScaleLimit_s, "ChangeScaleLimit");
    getStaticParam(&mSetValue_s, "SetValue");
}

}  // namespace uking::behavior
