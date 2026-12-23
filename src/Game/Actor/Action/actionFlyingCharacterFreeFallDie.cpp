#include "Game/Actor/Action/actionFlyingCharacterFreeFallDie.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

FlyingCharacterFreeFallDie::FlyingCharacterFreeFallDie(const InitArg& arg)
    : FlyingCharacterFreeFallBase(arg) {}

FlyingCharacterFreeFallDie::~FlyingCharacterFreeFallDie() = default;

bool FlyingCharacterFreeFallDie::init_(sead::Heap* heap) {
    return FlyingCharacterFreeFallBase::init_(heap);
}

void FlyingCharacterFreeFallDie::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyingCharacterFreeFallBase::enter_(params);
    act::disableAttClientsAndTgtBodyContact(mActor);
}

void FlyingCharacterFreeFallDie::leave_() {
    FlyingCharacterFreeFallBase::leave_();
}

void FlyingCharacterFreeFallDie::loadParams_() {
    FlyingCharacterFreeFallBase::loadParams_();
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mFallAS_s, "FallAS");
    getStaticParam(&mOnGroundAS_s, "OnGroundAS");
}

void FlyingCharacterFreeFallDie::calc_() {
    FlyingCharacterFreeFallBase::calc_();
}

void FlyingCharacterFreeFallDie::onFallStart() {
    if (mFallAS_s.isEmpty())
        return;
    playAS(mFallAS_s.cstr(), true, 0, 0, -1.0f);
}

void FlyingCharacterFreeFallDie::onLand() {
    if (mOnGroundAS_s.isEmpty())
        return;
    playAS(mOnGroundAS_s.cstr(), true, 0, 0, -1.0f);
}

void FlyingCharacterFreeFallDie::calcInAir(ksys::phys::CharacterController* controller) {
    FlyingCharacterFreeFallBase::calcInAir(controller);
}

}  // namespace uking::action
