#include "Game/Actor/Action/actionTurnToTargetASController.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

TurnToTargetASController::TurnToTargetASController(ksys::act::ai::ActionBase* action)
    : ASController(action) {}

static void calcUpDir(sead::Vector3f* up, const sead::Vector3f& gravity) {
    *up = -gravity;
    if (up->normalize() < sead::Mathf::epsilon())
        *up = sead::Vector3f::ey;
}

void TurnToTargetASController::enter(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f up;
    if (auto* controller = mAction->getActor()->getCharacterController())
        calcUpDir(&up, controller->getGravity());
    else
        up = sead::Vector3f::ey;

    sead::Vector3f target_dir;
    getTargetPos(&target_dir);
    target_dir -= mAction->getActor()->getMtx().getTranslation();
    ksys::util::projectOnPlane(&target_dir, target_dir, up);
    target_dir.normalize();

    sead::Vector3f front;
    mAction->getActor()->getMtx().getBase(front, 2);
    ksys::util::projectOnPlane(&front, front, up);
    front.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front, target_dir, sead::Vector3f::ey);
    mAction->getActor()->getASList()->x_6(sead::Mathf::rad2deg(angle) * axis.y, 9, 0);

    mFlags.reset(Flag::Changeable);
    mHasOvershot = false;
    mRotAxis = sead::Vector3f::ey;
    auto* actor = mAction->getActor();
    mRatio = 0;
    if (actor->getASList()) {
        ksys::as::ASEventInfo info;
        if (ai::checkASHoldEventStart(actor, 0x29, &info, 0, 0))
            rotateActorToFaceTargetAroundGravity(info.duration, actor);
    }
}

void TurnToTargetASController::calc() {
    auto* actor = mAction->getActor();
    auto* as_list = actor->getASList();
    if (!as_list)
        return;

    ksys::as::ASEventInfo info;
    if (ai::checkASHoldEventStart(actor, 0x29, &info, 0, 0)) {
        rotateActorToFaceTargetAroundGravity(info.duration, actor);
        if (*mIsJumpType_s)
            mFlags.reset(Flag::Changeable);
    } else if (as_list->checkEvent(0x29, nullptr, 0, 0, &ksys::as::ASPlayer::checkHoldEvent,
                                   true)) {
        rotateActorTowardsTargetUntilOvershootMaybe();
    } else {
        mFlags.set(Flag::Changeable);
        act::reduceAngularVelocityByRatio(actor, 0.4f);
    }
    dampActorVelocityExceptVertical();
}

void TurnToTargetASController::leave() {}

void TurnToTargetASController::dampActorVelocityExceptVertical() {
    act::dampHorizontalLinearVelocity(mAction->getActor(), -sead::Vector3f::ey, 0.1f);
}

void TurnToTargetASController::loadParams() {
    getStaticParam(&mAngSpd_s, "AngSpd");
    getStaticParam(&mIsJumpType_s, "IsJumpType");
}

}  // namespace uking::action
