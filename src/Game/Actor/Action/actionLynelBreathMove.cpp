#include "Game/Actor/Action/actionLynelBreathMove.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

LynelBreathMove::LynelBreathMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LynelBreathMove::~LynelBreathMove() = default;

bool LynelBreathMove::init_(sead::Heap* heap) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000);
    return true;
}

void LynelBreathMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000);
    mVelocity = mActor->getVelocity();
    if (auto* body = mActor->getMainBody()) {
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
        body->setGravityFactor(0);
        body->setFrictionScale(0);
    }
    mVibrateCheck.reset();
    _d0 = true;
}

void LynelBreathMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void LynelBreathMove::loadParams_() {}

void LynelBreathMove::calc_() {
    mVibrateCheck.update(mActor->getMtx().getTranslation());
    ksys::act::setPhysicsLinearVelocity(mActor, mVelocity);
    _d0 = false;
}

}  // namespace uking::action
