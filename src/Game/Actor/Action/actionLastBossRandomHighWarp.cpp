#include "Game/Actor/Action/actionLastBossRandomHighWarp.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

LastBossRandomHighWarp::LastBossRandomHighWarp(const InitArg& arg) : LastBossNormalWarp(arg) {}

LastBossRandomHighWarp::~LastBossRandomHighWarp() = default;

bool LastBossRandomHighWarp::init_(sead::Heap* heap) {
    if (!LastBossNormalWarp::init_(heap))
        return false;

    _11c = 0;
    return true;
}

void LastBossRandomHighWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    LastBossNormalWarp::enter_(params);
}

void LastBossRandomHighWarp::leave_() {
    LastBossNormalWarp::leave_();
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    if (auto* body = controller->getRigidBody()) {
        if (auto* physics = mActor->getPhysics()) {
            body->setContactLayerAndHandler(
                ksys::phys::ContactLayer::EntityHitOnlyGround,
                physics->getGroupHandler(ksys::phys::ContactLayerType::Entity));
        }
    }
}

void LastBossRandomHighWarp::loadParams_() {
    LastBossNormalWarp::loadParams_();
    getStaticParam(&mHighPosWarpRate_s, "HighPosWarpRate");
    getStaticParam(&mRandomRate_s, "RandomRate");
    getStaticParam(&mHighOffsetY_s, "HighOffsetY");
    getStaticParam(&mLifeCondition_s, "LifeCondition");
}

void LastBossRandomHighWarp::calc_() {
    LastBossNormalWarp::calc_();
}

bool LastBossRandomHighWarp::shouldSnapWarpPosToGround() const {
    if (_118)
        return false;
    return *mIsWarpAtGround_s;
}

f32 LastBossRandomHighWarp::getWarpPosHeightOffset() const {
    if (_118)
        return *mHighOffsetY_s;
    return LastBossNormalWarp::getWarpPosHeightOffset();
}

}  // namespace uking::action
