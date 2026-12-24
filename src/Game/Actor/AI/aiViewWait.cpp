#include "Game/Actor/AI/aiViewWait.h"
#include <cmath>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

ViewWait::ViewWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void ViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isFacingTarget())
        changeToWait();
    else
        changeToTurn();
}

void ViewWait::calc_() {
    mTurnTimer.update();
    if (handleStateTransition())
        return;

    auto* child = getCurrentChild();
    if (!*mCheckOnce_s && isCurrentChild("待機")) {
        if (isFacingTarget()) {
            mIsTurnTimerActive = false;
        } else if (!mIsTurnTimerActive) {
            mIsTurnTimerActive = true;
            mTurnTimer.reset(sead::GlobalRandom::instance()->getS32Range(4, 7));
        } else {
            mTurnTimer.update();
        }

        if (child->isChangeable() && mIsTurnTimerActive &&
            mTurnTimer.value <= sead::Mathf::epsilon()) {
            changeToTurn();
            return;
        }
    }

    child->setDynamicParam(getTargetPos(), "TargetPos");
}

bool ViewWait::handleStateTransition() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("待機")) {
            setFinished();
        } else if (isCurrentChild("回転")) {
            changeToWait();
            return true;
        }
    }
    return false;
}

void ViewWait::changeToWait() {
    mIsTurnTimerActive = false;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getTargetPos(), "TargetPos", -1);
    addChildParams(&params);
    changeChild("待機", &params);
}

void ViewWait::changeToTurn() {
    mIsTurnTimerActive = false;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getTargetPos(), "TargetPos", -1);
    addChildParams(&params);
    changeChild("回転", &params);
}

bool ViewWait::isFacingTarget() {
    sead::Vector3f front;
    mActor->getMtx().getBase(front, 2);
    front.y = 0.0f;
    front.normalize();

    sead::Vector3f up;
    if (auto* controller = mActor->getCharacterController())
        up = controller->getUpDir();
    else
        up = sead::Vector3f::ey;

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f diff;
    diff.set(getTargetPos());
    diff -= pos;
    ksys::util::projectOnPlane(&diff, diff, up);
    diff.y = 0.0f;
    const f32 distance = diff.normalize();
    if (distance <= sead::Mathf::epsilon() && distance >= -sead::Mathf::epsilon())
        return true;
    return front.dot(diff) >= std::cos(*mTurnStartAngle_s);
}

void ViewWait::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
