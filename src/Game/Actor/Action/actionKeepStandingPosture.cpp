#include "Game/Actor/Action/actionKeepStandingPosture.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

KeepStandingPosture::KeepStandingPosture(const InitArg& arg) : ksys::act::ai::Action(arg) {}

KeepStandingPosture::~KeepStandingPosture() = default;

bool KeepStandingPosture::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void KeepStandingPosture::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->setFlag(ksys::act::Actor::ActorFlag::_3a, true);
}

void KeepStandingPosture::leave_() {
    ksys::act::ai::Action::leave_();
}

void KeepStandingPosture::loadParams_() {}

// NON_MATCHING: the original code uses a store pair for the last two matrix elements
void KeepStandingPosture::calc_() {
    auto* body = mActor->getMainBody();
    sead::Matrix34f mtx;
    body->getTransform(&mtx);
    mtx(2, 1) = 0.0f;
    mtx(1, 0) = 0.0f;
    mtx(0, 1) = 0.0f;
    mtx(1, 1) = 1.0f;
    mtx(1, 2) = 0.0f;
    sead::Vector3f velocity;
    body->computeAngularVelocity(&velocity, mtx);
    body->setAngularVelocity(velocity);
}

}  // namespace uking::action
