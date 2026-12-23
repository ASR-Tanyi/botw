#include "Game/Actor/Action/actionChemicalPhysBall.h"
#include "Game/Actor/actAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ChemicalPhysBall::ChemicalPhysBall(const InitArg& arg) : ChemicalAttack(arg) {}

ChemicalPhysBall::~ChemicalPhysBall() = default;

bool ChemicalPhysBall::init_(sead::Heap* heap) {
    return ChemicalAttack::init_(heap);
}

void ChemicalPhysBall::enter_(ksys::act::ai::InlineParamPack* params) {
    ChemicalAttack::enter_(params);
    mPrevPos = mActor->getMtx().getTranslation();
    mMoveDistance = 0;
    if (*mDeleteTime_s >= 0) {
        const f32 time = getDeleteTime();
        mTimer = ksys::Timer(time, time);
        mHasDeleteTime = true;
    } else {
        mHasDeleteTime = false;
    }
}

void ChemicalPhysBall::leave_() {
    ChemicalAttack::leave_();
}

void ChemicalPhysBall::loadParams_() {
    ChemicalAttack::loadParams_();
    getStaticParam(&mDeleteTime_s, "DeleteTime");
}

void ChemicalPhysBall::calc_() {
    ChemicalAttack::calc_();
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    mMoveDistance += (pos - mPrevPos).length();
    mPrevPos = pos;
    if (mHasDeleteTime)
        mTimer.update();
}

void ChemicalPhysBall::updateMove() {}

bool ChemicalPhysBall::shouldDelete() {
    if (act::hasAttackInfo(mActor))
        return true;
    if (mMoveDistance > getRange())
        return true;
    if (mHasDeleteTime)
        return mTimer.value <= sead::Mathf::epsilon();
    return false;
}

f32 ChemicalPhysBall::getDeleteTime() {
    return *mDeleteTime_s;
}

}  // namespace uking::action
