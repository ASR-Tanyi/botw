#include "Game/Actor/Action/actionFlyingCharacterFreeFallBase.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

FlyingCharacterFreeFallBase::FlyingCharacterFreeFallBase(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

FlyingCharacterFreeFallBase::~FlyingCharacterFreeFallBase() = default;

bool FlyingCharacterFreeFallBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FlyingCharacterFreeFallBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void FlyingCharacterFreeFallBase::leave_() {
    if (*mIsSetBackLastState_s)
        mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(mActor));
}

void FlyingCharacterFreeFallBase::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mIsControlRotation_s, "IsControlRotation");
    getStaticParam(&mIsSetBackLastState_s, "IsSetBackLastState");
}

void FlyingCharacterFreeFallBase::calc_() {
    ksys::act::ai::Action::calc_();
}

void FlyingCharacterFreeFallBase::onFallStart() {}

void FlyingCharacterFreeFallBase::playFallAS() {}

void FlyingCharacterFreeFallBase::onLand() {}

void FlyingCharacterFreeFallBase::playOnGroundAS() {}

void FlyingCharacterFreeFallBase::calcOnGround(ksys::phys::CharacterController* controller) {}

bool FlyingCharacterFreeFallBase::isOnGround() {
    auto* actor = mActor;
    if (act::hasSteepContact(actor, false))
        return true;
    return act::isBgGroundHit(actor, false);
}

}  // namespace uking::action
