#include "Game/Actor/Action/actionAvoidingCloseMoveBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

AvoidingCloseMoveBase::AvoidingCloseMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AvoidingCloseMoveBase::~AvoidingCloseMoveBase() = default;

bool AvoidingCloseMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AvoidingCloseMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mAvoidOffset.x = 0;
    mAvoidOffset.y = 0;
    mAvoidOffset.z = 0;
    act::initActorRotationMatrix2(&mRotMtx, actor);
    const f32 rot_speed = actor->getAngVelocity().length();
    mRotSpeed = rot_speed > *mRotSpd_s ? *mRotSpd_s : rot_speed;
    mTimer = ksys::Timer(6.0f, 6.0f);
    mFlags.set(Flag::Changeable);
}

void AvoidingCloseMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void AvoidingCloseMoveBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AvoidingCloseMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

ksys::act::AwarenessTargetMaybe* AvoidingCloseMoveBase::getNearbyActor(s32 idx) const {
    return nullptr;
}

bool AvoidingCloseMoveBase::isIgnoredNearbyActor(ksys::act::AwarenessTargetMaybe* target) const {
    return false;
}

f32 AvoidingCloseMoveBase::getSpeed() const {
    return *mSpeed_s;
}

void AvoidingCloseMoveBase::applyRotationToCharacterController(const sead::Matrix34f& mtx) {
    if (auto* controller = mActor->getCharacterController())
        controller->setRotationMaybe(mtx);
}

bool AvoidingCloseMoveBase::moveCharacterController(f32 ratio,
                                                    ksys::phys::CharacterController* controller,
                                                    const sead::Vector3f& dir) {
    return true;
}

}  // namespace uking::action
