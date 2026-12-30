#include "Game/Actor/Action/actionLastBossPostNormalWarp.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

LastBossPostNormalWarp::LastBossPostNormalWarp(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossPostNormalWarp::~LastBossPostNormalWarp() = default;

bool LastBossPostNormalWarp::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossPostNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void LastBossPostNormalWarp::leave_() {
    if (auto* controller = mActor->getCharacterController()) {
        controller->setLinearVelocity(sead::Vector3f::zero);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }

    if (!*mIsKeepDisableDraw_d) {
        if (auto* client = mActor->getAttention()->getClientByName("LockOn"))
            client->enable();
        if (auto* client = mActor->getAttention()->getClientByName("AutoAim"))
            client->enable();
        enableTgtRigidBodies();
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_10000);
    }

    if (!*mIsTurnToTarget_s)
        ai::resumeActorBoneControl(mActor);
}

bool LastBossPostNormalWarp::isFinished() const {
    if ((!_70 && isFinishedAS(0, 0) && *mWaitTime_s <= 0) ||
        (_70 && _78.value <= sead::Mathf::epsilon())) {
        if (!*mIsCheckDistFromTarget_s)
            return true;
        return !((mActor->getMtx().getTranslation() - *mTargetPos_d).length() >= 140.0f);
    }
    return false;
}

bool LastBossPostNormalWarp::isFailed() const {
    if ((!_70 && isFinishedAS(0, 0) && *mWaitTime_s <= 0) || _78.value <= sead::Mathf::epsilon()) {
        if (*mIsCheckDistFromTarget_s &&
            (mActor->getMtx().getTranslation() - *mTargetPos_d).length() >= 140.0f) {
            return true;
        }
    }
    return false;
}

void LastBossPostNormalWarp::updateWarpEffect(ksys::act::Actor* actor, f32 value, bool x) {
    act::setWarpEffectValueWithLinkedEnemies(actor, value, x);
}

void LastBossPostNormalWarp::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoCryAnime_s, "NoCryAnime");
    getStaticParam(&mIsTurnToTarget_s, "IsTurnToTarget");
    getStaticParam(&mIsCheckDistFromTarget_s, "IsCheckDistFromTarget");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsKeepDisableDraw_d, "IsKeepDisableDraw");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LastBossPostNormalWarp::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
