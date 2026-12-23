#include "KingSystem/ActorSystem/actRayCastUtil.h"
#include "KingSystem/ActorSystem/actBaseProcAccessor.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCast.h"

namespace ksys::act {

void acquireActorFromBody(BaseProcAccessor* accessor, phys::RigidBody* body) {
    if (auto* tag = sead::DynamicCast<PhysicsUserTag>(body->getUserTag()))
        tag->acquireActor(accessor);
}

void enableGroundLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundRough);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundSmooth);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityTree);
}

void enableGroundLayersNoTree(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundRough);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundSmooth);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
}

void enableNPCGroundObjectRopeLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityNPC);
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundRough);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundSmooth);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityTree);
    ray_cast->enableLayer(phys::ContactLayer::EntityObject);
    ray_cast->enableLayer(phys::ContactLayer::EntitySmallObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityRope);
}

void enableNPCGroundLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityNPC);
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundRough);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundSmooth);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityTree);
}

void enableGroundObjectRopeLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundRough);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundSmooth);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityTree);
    ray_cast->enableLayer(phys::ContactLayer::EntityObject);
    ray_cast->enableLayer(phys::ContactLayer::EntitySmallObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityRope);
}

void enableGroundObjectLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundRough);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundSmooth);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityTree);
    ray_cast->enableLayer(phys::ContactLayer::EntityObject);
}

void enableWaterLayer(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityWater);
}

void enableObjectGroundNPCRagdollLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityNPC);
    ray_cast->enableLayer(phys::ContactLayer::EntityRagdoll);
}

void enableObjectGroundNPCRagdollPlayerLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityNPC);
    ray_cast->enableLayer(phys::ContactLayer::EntityRagdoll);
    ray_cast->enableLayer(phys::ContactLayer::EntityPlayer);
}

}  // namespace ksys::act
