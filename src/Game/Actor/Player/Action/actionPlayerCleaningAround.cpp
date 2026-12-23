#include "Game/Actor/Player/Action/actionPlayerCleaningAround.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

PlayerCleaningAround::PlayerCleaningAround(const InitArg& arg) : PlayerAction(arg) {}

PlayerCleaningAround::~PlayerCleaningAround() = default;

bool PlayerCleaningAround::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerCleaningAround::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

// NON_MATCHING: the argument of sub_7100F5F458 is a 64-bit zero
void PlayerCleaningAround::leave_() {
    if (auto* controller = mActor->getCharacterController()) {
        controller->setGravityFactor(1.0f);
        controller->sub_7100F63388(false, -1);
        controller->sub_7100F5F458(ksys::phys::CharacterState::OnGround);
    }
}

void PlayerCleaningAround::loadParams_() {
    getStaticParam(&mCleaningTime_s, "CleaningTime");
}

void PlayerCleaningAround::calc_() {
    if (!(getPlayer()->_1844.value <= sead::Mathf::epsilon())) {
        getPlayer()->_1844.update();
        return;
    }

    if (auto* body_set = mActor->getPhysics()->findRigidBodySet("Player")) {
        auto* body = body_set->findBodyByHavokName("Cleaning");
        if (body && body->isAddedToWorld())
            body->removeFromWorld();
    }
    setFinished();
}

}  // namespace uking::action
