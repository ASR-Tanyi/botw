#include "Game/gameRayCastHelper.h"

namespace uking {

RayCastHelper::RayCastHelper(ksys::phys::GroundHit ground_hit) : mRayCast(nullptr, ground_hit) {}

RayCastHelper::~RayCastHelper() = default;

bool RayCastHelper::cast() {
    return mRayCast.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

void RayCastHelper::setStart(const sead::Vector3f& start) {
    mRayCast.setStart(start);
    mStart = start;
}

void RayCastHelper::setEnd(const sead::Vector3f& end) {
    mRayCast.setEnd(end);
    mEnd = end;
}

void RayCastHelper::getHitPosition(sead::Vector3f* position) const {
    mRayCast.getHitPosition(position);
}

void RayCastHelper::getHitNormal(sead::Vector3f* normal) const {
    mRayCast.getHitNormal(normal);
}

void RayCastHelper::sub_710090D728() {
    mRayCast.set99(true);
}

void RayCastHelper::enableGroundLayers() {
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGround);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityTree);
}

void RayCastHelper::enableWaterLayer() {
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityWater);
}

void RayCastHelper::enableAimTargetLayers() {
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityNPC);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityObject);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntitySmallObject);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityRope);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGround);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityTree);
}

void RayCastHelper::enableCharacterAndObjectLayers() {
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityPlayer);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityNPC);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityObject);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntitySmallObject);
}

void RayCastHelper::enableGroundTreeObjectLayers() {
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGround);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityTree);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityObject);
}

void RayCastHelper::enableGroundTreeObjectWaterLayers() {
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGround);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityTree);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityObject);
    mRayCast.enableLayer(ksys::phys::ContactLayer::EntityWater);
}

}  // namespace uking
