#include "Game/Actor/Action/actionLastBossFlyWait.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

LastBossFlyWait::LastBossFlyWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossFlyWait::~LastBossFlyWait() = default;

bool LastBossFlyWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossFlyWait::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsResetEndTime_d || mEndTimer.value <= 0.0f) {
        mTimer.reset(*mTime_s);
        const f32 rand = *mEndTimeRandRange_s * sead::GlobalRandom::instance()->getF32();
        mEndTimer.reset(*mEndTime_s + rand);
    }

    mBaseHeight = mActor->getMtx()(1, 3) + *mBaseYOffset_s;
    _94 = 0.5f;
    _98 = 0;
    playAS(mWaitAS_s.cstr(), true, 0, 0, -1.0f);
    if (*mEndTime_s <= 0.0f)
        setFinished();
}

void LastBossFlyWait::leave_() {
    if (auto* controller = mActor->getCharacterController()) {
        controller->setLinearVelocity(sead::Vector3f::zero);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }
}

void LastBossFlyWait::loadParams_() {
    getStaticParam(&mDamageCounter_s, "DamageCounter");
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mMoveRate_s, "MoveRate");
    getStaticParam(&mEndTime_s, "EndTime");
    getStaticParam(&mEndTimeRandRange_s, "EndTimeRandRange");
    getStaticParam(&mBaseYOffset_s, "BaseYOffset");
    getStaticParam(&mIsChemicalOff_s, "IsChemicalOff");
    getStaticParam(&mWaitAS_s, "WaitAS");
    getDynamicParam(&mIsResetEndTime_d, "IsResetEndTime");
}

void LastBossFlyWait::calc_() {
    ksys::act::ai::Action::calc_();
}

void LastBossFlyWait::onASTriggerEvent() {}

}  // namespace uking::action
