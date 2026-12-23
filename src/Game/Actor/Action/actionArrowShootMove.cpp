#include "Game/Actor/Action/actionArrowShootMove.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

ArrowShootMove::ArrowShootMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void ArrowShootMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ArrowShootMove::leave_() {
    if (!_149)
        requestHitReactionFromAttackInfo();
    if (mAtkBody) {
        mAtkBody->setLinearVelocity(sead::Vector3f::zero);
        mAtkBody->setAngularVelocity(sead::Vector3f::zero);
        act::removeAttackRigidBodyFromWorld(mAtkBody);
    }
}

void ArrowShootMove::loadParams_() {
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mFirstSpeed_d, "FirstSpeed");
    getDynamicParam(&mAccel_d, "Accel");
    getDynamicParam(&mAimSpeed_d, "AimSpeed");
    getDynamicParam(&mFallAccel_d, "FallAccel");
    getDynamicParam(&mFallAimSpeed_d, "FallAimSpeed");
    getDynamicParam(&mGravity_d, "Gravity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAtPoint_d, "AtPoint");
    getDynamicParam(&mAtRange_d, "AtRange");
    getDynamicParam(&mAtImpulse_d, "AtImpulse");
    getDynamicParam(&mAtImpact_d, "AtImpact");
    getDynamicParam(&mRelativeVel_d, "RelativeVel");
    getDynamicParam(&mAtAttr_d, "AtAttr");
    getStaticParam(&mFallSpeedRatioByRange_s, "FallSpeedRatioByRange");
    getDynamicParam(&mAtMinDamage_d, "AtMinDamage");
}

void ArrowShootMove::calc_() {
    ksys::act::ai::Action::calc_();
}

f32 ArrowShootMove::getStickOffset() {
    return 0.5f;
}

bool ArrowShootMove::isSpecialHitActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return false;
}

void ArrowShootMove::onHitSpecialActor(bool* x,
                                       const ksys::act::ActorLinkConstDataAccess& accessor) {}

void ArrowShootMove::calcAimDir(sead::Vector3f* dir) {
    *dir = _e4;
}

bool ArrowShootMove::shouldStartFall() {
    if (*mAtRange_d <= 10.0f)
        return true;
    sead::Vector3f diff = _11c;
    diff -= mActor->getMtx().getTranslation();
    return diff.length() >= *mAtRange_d;
}

f32 ArrowShootMove::getRayCastExtraDist() {
    return 0.0f;
}

void ArrowShootMove::onStick() {}

}  // namespace uking::action
