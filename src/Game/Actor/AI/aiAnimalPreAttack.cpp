#include "Game/Actor/AI/aiAnimalPreAttack.h"
#include <math/seadMatrix.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

AnimalPreAttack::AnimalPreAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AnimalPreAttack::~AnimalPreAttack() = default;

bool AnimalPreAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AnimalPreAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mForceEndTime_s;
    mForceEndTimer.setRange(time, time + 15);
    mForceEndTimer.reset();

    const f32 distance = (mActor->getMtx().getTranslation() - *mTargetPos_d).length();
    if (!(distance > *mKeepDistCheckLength_s) || isBlockedAwayFromTarget())
        changeToKeepDistance();
    else
        changeToTurn();
}

void AnimalPreAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline void AnimalPreAttack::changeToKeepDistance() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("距離を取る", &params);
}

inline void AnimalPreAttack::changeToTurn() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("対象を向く", &params);
}

bool AnimalPreAttack::isBlockedAwayFromTarget() const {
    if (!mActor)
        return false;

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f dir;
    mActor->getMtx().getBase(dir, 2);
    dir = *mTargetPos_d - pos;
    dir.normalize();

    const sead::Vector3f axis = sead::Vector3f::ey;
    sead::Matrix34f mtx;
    mtx.makeR(axis * sead::Mathf::pi());
    dir.rotate(mtx);
    return act::isNavMeshPathBlocked(mActor, dir, *mBackCliffCheckLength_s, nullptr, false,
                                     nullptr);
}

// NON_MATCHING: address of mForceEndTimer
void AnimalPreAttack::calc_() {
    if (isFinished() || isFailed())
        return;

    mForceEndTimer.update();
    if (isCurrentChild("対象を向く") && mForceEndTimer.hasEnded())
        setFinished();

    const s32 distance = (mActor->getMtx().getTranslation() - *mTargetPos_d).length();
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (distance <= *mKeepDistCheckLength_s && !isBlockedAwayFromTarget()) {
            if (mForceEndTimer.hasEnded())
                setFinished();
            else
                changeToKeepDistance();
        } else if (isCurrentChild("対象を向く")) {
            setFinished();
        } else {
            changeToTurn();
        }
        return;
    }

    if (child->isChangeable()) {
        if (isCurrentChild("距離を取る") && distance >= *mKeepDistCheckLength_s + 1.0f) {
            changeToTurn();
            return;
        }
        if (isCurrentChild("対象を向く") && distance <= *mKeepDistCheckLength_s - 1.0f &&
            !isBlockedAwayFromTarget()) {
            changeToKeepDistance();
            return;
        }
    }
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void AnimalPreAttack::loadParams_() {
    getStaticParam(&mForceEndTime_s, "ForceEndTime");
    getStaticParam(&mKeepDistCheckLength_s, "KeepDistCheckLength");
    getStaticParam(&mBackCliffCheckLength_s, "BackCliffCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
