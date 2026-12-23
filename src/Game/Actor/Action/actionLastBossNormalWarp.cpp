#include "Game/Actor/Action/actionLastBossNormalWarp.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

LastBossNormalWarp::LastBossNormalWarp(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossNormalWarp::~LastBossNormalWarp() {
    if (auto* physics = mActor->getPhysics())
        physics->setGroupHandler(physics->getOwnGroupHandler(ksys::phys::ContactLayerType::Entity));
}

bool LastBossNormalWarp::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void LastBossNormalWarp::leave_() {
    if (!_b2) {
        _b2 = true;
        if (auto* controller = mActor->getCharacterController()) {
            controller->sub_7100F60604();
            if (auto* physics = mActor->getPhysics()) {
                physics->setGroupHandler(
                    physics->getOwnGroupHandler(ksys::phys::ContactLayerType::Entity));
                if (!*mIsKeepDisableDraw_d)
                    physics->sub_7100FBAD74();
            }
        }
    }

    if (auto* controller = mActor->getCharacterController()) {
        controller->sub_7100F63554(true);
        controller->clearEntityMotionFlag10(true);
        controller->clearEntityMotionFlag4(true);
    }
}

void LastBossNormalWarp::loadParams_() {
    getStaticParam(&mOffsetLength_s, "OffsetLength");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mCheckShapeRadius_s, "CheckShapeRadius");
    getStaticParam(&mIsUseChangePos_s, "IsUseChangePos");
    getStaticParam(&mIsEscapeFromPlayer_s, "IsEscapeFromPlayer");
    getStaticParam(&mIsWarpAtGround_s, "IsWarpAtGround");
    getStaticParam(&mIsChasePlayer_s, "IsChasePlayer");
    getStaticParam(&mDisableGroundHit_s, "DisableGroundHit");
    getStaticParam(&mDisableAirWallHit_s, "DisableAirWallHit");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getStaticParam(&mHomePosOffset_s, "HomePosOffset");
    getDynamicParam(&mIsReturnHome_d, "IsReturnHome");
    getDynamicParam(&mIsForceWarp_d, "IsForceWarp");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsKeepDisableDraw_d, "IsKeepDisableDraw");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LastBossNormalWarp::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
