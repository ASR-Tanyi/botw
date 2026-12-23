#include "Game/Actor/Action/actionGanonThrowFireBall.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

GanonThrowFireBall::GanonThrowFireBall(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GanonThrowFireBall::~GanonThrowFireBall() = default;

bool GanonThrowFireBall::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GanonThrowFireBall::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    placePartsActorAtWeaponL(0);
}

void GanonThrowFireBall::leave_() {
    ksys::act::ai::Action::leave_();
}

void GanonThrowFireBall::loadParams_() {
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mFireBallScale_s, "FireBallScale");
    getStaticParam(&mBallAppearOffset_s, "BallAppearOffset");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mThrowPartsName_d, "ThrowPartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool GanonThrowFireBall::isFinished() const {
    return isFinishedAS(0, 0);
}

void GanonThrowFireBall::calc_() {
    if (ai::checkASTriggerEvent(mActor, 0x47, nullptr, 0, 0))
        throwBall(0);
    if (isFinishedAS(0, 0))
        setFinished();
}

const sead::SafeString& GanonThrowFireBall::getBallActorName(s32 idx) const {
    return mThrowPartsName_d;
}

void GanonThrowFireBall::getBallSpawnOffset(sead::Vector3f* offset, s32 idx) const {
    offset->x = 0;
    offset->y = *mBallAppearOffset_s;
    offset->z = 0;
}

}  // namespace uking::action
