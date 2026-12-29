#include "Game/Actor/actAirWall.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAirWall.h"

namespace uking::act {

ksys::act::BaseProc* AirWall::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) AirWall(arg);
}

void AirWall::preDelete2_(const PreDeleteArg& arg) {
    AreaActor::preDelete2_(arg);
    mColBodySetup = nullptr;
}

void AirWall::setColBodySetupOverride(ColBodySetup* setup) {
    mColBodySetup = setup;
    requestSetUpMaybe();
}

void AirWall::setMaterialMaskSetupOverride(MaterialMaskSetup* setup) {
    mMaterialMaskSetup = setup;
    requestSetUpMaybe();
}

void AirWall::setUpColBody(ksys::phys::RigidBody* body) {
    AreaActor::setUpColBody(body);
    body->setContactNone();

    if (mColBodySetup) {
        mColBodySetup->invoke(body);
        return;
    }

    u32 mask = 0;
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Camera);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::AttackHitPlayer);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::AttackHitEnemy);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::CameraBody);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::IK);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Grudge);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::LineOfSight);
    body->setGroundHitMask(body->getContactLayer(), mask);
}

void AirWall::setUpMaterialMask() {
    if (mMaterialMaskSetup) {
        mMaterialMaskSetup->invoke();
        return;
    }

    applyMaterialMask(ksys::phys::MaterialMask(u32(ksys::phys::Material::AirWall)));
}

void AirWall::setUpContactLayers() {
    if (auto* info = mCollisionInfo) {
        info->enableLayer(ksys::phys::ContactLayer::EntityPlayer);
        info->enableLayer(ksys::phys::ContactLayer::EntityNPC);
    }

    if (auto* info = mContactPointInfo) {
        info->subscribeToLayer(ksys::phys::ContactLayer::EntityPlayer);
        info->subscribeToLayer(ksys::phys::ContactLayer::EntityNPC);
    }
}

ksys::phys::ContactLayer AirWall::getContactLayer() {
    if (getParam()) {
        if (auto* params = getParam()->getRes().mGParamList) {
            if (auto* air_wall = params->getAirWall()) {
                if (air_wall->mLayer.ref() == "Ground")
                    return ksys::phys::ContactLayer::EntityGround;
            }
        }
    }
    return ksys::phys::ContactLayer::EntityAirWall;
}

}  // namespace uking::act
