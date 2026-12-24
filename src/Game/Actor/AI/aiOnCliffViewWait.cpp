#include "Game/Actor/AI/aiOnCliffViewWait.h"
#include <cmath>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

OnCliffViewWait::OnCliffViewWait(const InitArg& arg) : ViewWait(arg) {}

OnCliffViewWait::~OnCliffViewWait() = default;

bool OnCliffViewWait::init_(sead::Heap* heap) {
    return ViewWait::init_(heap);
}

void OnCliffViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    ViewWait::enter_(params);
}

void OnCliffViewWait::calc_() {
    ViewWait::calc_();
}

void OnCliffViewWait::leave_() {
    ViewWait::leave_();
}

bool OnCliffViewWait::isFacingTarget() {
    if (!*mOnCliffTurn_m)
        return true;

    auto* actor = mActor;
    sead::Vector3f diff;
    actor->getMtx().getTranslation(diff);
    diff -= *mTargetPos_d;
    diff = -diff;
    diff.normalize();
    sead::Vector3f up;
    actor->getMtx().getBase(up, 1);
    ksys::util::projectOnPlane(&diff, diff, up);
    diff.normalize();
    return actor->getMtx().getBase(2).dot(diff) >= std::cos(*mTurnStartAngle_s);
}

void OnCliffViewWait::loadParams_() {
    ViewWait::loadParams_();
    getMapUnitParam(&mOnCliffTurn_m, "OnCliffTurn");
}

}  // namespace uking::ai
