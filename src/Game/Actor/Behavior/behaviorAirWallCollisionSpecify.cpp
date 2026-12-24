#include "Game/Actor/Behavior/behaviorAirWallCollisionSpecify.h"
#include "Game/Actor/actAirWall.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"

namespace uking::behavior {

AirWallCollisionSpecify::AirWallCollisionSpecify(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

void AirWallCollisionSpecify::setUpColBodyHitEntities(ksys::phys::RigidBody* body) {
    u32 mask = 0;
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::NPC);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Animal);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Camera);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::AttackHitPlayer);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::AttackHitEnemy);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Arrow);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Bomb);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Magnet);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::CameraBody);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::IK);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Grudge);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::MovingTrolley);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::LineOfSight);
    body->setGroundHitMask(body->getContactLayer(), mask);

    body->enableContactLayer(ksys::phys::ContactLayer::EntityObject);
    body->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityGroundObject);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityRope);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityTree);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityHitOnlyGround);
}

inline void AirWallCollisionSpecify::updateCollisionType() {
    if (mCollisionType == *mAirWallCollision_m)
        return;

    bool override_setup = true;
    switch (*mAirWallCollision_m) {
    case 1:
        mColBodySetup.setFunction(&AirWallCollisionSpecify::setUpColBodyHitEntities);
        break;
    case 2:
        mColBodySetup.setFunction(&AirWallCollisionSpecify::setUpColBodyGroundHit2Only);
        break;
    default:
        override_setup = false;
        break;
    }

    if (auto* wall = act::AirWall::fromActor(mActor)) {
        wall->setColBodySetupOverride(override_setup ? &mColBodySetup : nullptr);
        mCollisionType = *mAirWallCollision_m;
    }
}

void AirWallCollisionSpecify::enter() {
    mCollisionType = 3;
    updateCollisionType();
}

void AirWallCollisionSpecify::calc() {
    updateCollisionType();
}

void AirWallCollisionSpecify::loadParams() {
    getMapUnitParam(&mAirWallCollision_m, "AirWallCollision");
}

void AirWallCollisionSpecify::setUpColBodyGroundHit2Only(ksys::phys::RigidBody* body) {
    const u32 mask = ksys::phys::orEntityGroundHitMask(0, ksys::phys::GroundHit::NPC);
    body->setGroundHitMask(body->getContactLayer(), mask);
}

}  // namespace uking::behavior
