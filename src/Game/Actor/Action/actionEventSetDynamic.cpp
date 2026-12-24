#include "Game/Actor/Action/actionEventSetDynamic.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

EventSetDynamic::EventSetDynamic(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSetDynamic::~EventSetDynamic() = default;

bool EventSetDynamic::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventSetDynamic::oneShot_() {
    auto* actor = mActor;
    auto* controller = actor->getCharacterController();
    auto* body = actor->getMainBody();
    if (*mIsChangeToFixedInDemo_a) {
        if (controller) {
            controller->getFlags118().reset(0xc00);
            *mIsChangeToFixedInDemo_a = false;
        } else if (body) {
            body->setFixed(ksys::phys::Fixed{false}, ksys::phys::PreserveVelocities{false});
            *mIsChangeToFixedInDemo_a = false;
        }
    }
    return true;
}

void EventSetDynamic::loadParams_() {
    getAITreeVariable(&mIsChangeToFixedInDemo_a, "IsChangeToFixedInDemo");
}

}  // namespace uking::action
