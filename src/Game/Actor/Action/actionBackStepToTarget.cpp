#include "Game/Actor/Action/actionBackStepToTarget.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

BackStepToTarget::BackStepToTarget(const InitArg& arg) : ActionEx(arg) {}

bool BackStepToTarget::isChangeable() const {
    return false;
}

void BackStepToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getCharacterController();
    playStartAS();
    _58 = 0.0f;
    act::initActorRotationMatrix2(&_5c, mActor);
    _bc = 0;
    act::initActorRotationMatrix2(&_5c, mActor);

    auto* controller = mActor->getCharacterController();
    _b4 = controller ? -controller->getGravity().length() * controller->getGravityFactor() : 0.0f;
    controller = mActor->getCharacterController();
    _b8 = controller ? controller->sub_7100F62B78() : 0.0f;

    ai::addDamageCallback(mActor, 4, &_80);
}

// NON_MATCHING: swapped operands in the normalize multiplications
void BackStepToTarget::leave_() {
    const f32 gravity = _b4;
    if (auto* controller = mActor->getCharacterController()) {
        sead::Vector3f dir;
        dir.e = controller->getGravity().e;
        dir.normalize();
        dir *= -gravity;
        controller->setGravity(dir);
    }

    const f32 value = _b8;
    if (auto* controller = mActor->getCharacterController())
        controller->sub_7100F62B70(value);

    ai::removeDamageCallback(mActor, &_80);
}

void BackStepToTarget::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mJumpGravity_s, "JumpGravity");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mCheckRotEvent_s, "CheckRotEvent");
}

void BackStepToTarget::calc_() {
    switch (_bc) {
    case 0:
        updateMoveVelocity();
        if (isFinishedAS(0, 0)) {
            startJump();
            _bc = 1;
        }
        break;
    case 1:
        updateMoveVelocity();
        if (isNearGroundWhileFalling()) {
            playPreLandAS();
            _bc = 2;
            break;
        }
        [[fallthrough]];
    case 2:
        if (act::isBgGroundHit(mActor, false)) {
            playEndAS();
            _bc = 3;
        }
        break;
    case 3:
        applyStopSpeedRatio();
        if (isFinishedAS(0, 0))
            setFinished();
        break;
    }
    rotateToTarget();
}

f32 BackStepToTarget::getJumpHeight() const {
    return *mJumpHeight_s;
}

void BackStepToTarget::getDirToTarget(sead::Vector3f* dir, const sead::Vector3f& normal) const {
    sead::Vector3f diff = *mTargetPos_d - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&diff, diff, normal);
    diff.normalize();
    *dir = diff;
}

void BackStepToTarget::updateMoveVelocity() {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;
    controller->setMoveSpeed(_58 * 30.0f);
    act::setCharacterControllerFrontDir(controller, _a8);
}

void BackStepToTarget::applyStopSpeedRatio() {
    act::dampLinearVelocity(mActor, *mStopSpeedRatio_s);
}

void BackStepToTarget::applyStopRotSpeedRatio() {
    if (auto* controller = mActor->getCharacterController())
        act::dampCharacterControllerAngularVelocity(controller, *mStopRotSpeedRatio_s);
}

}  // namespace uking::action
