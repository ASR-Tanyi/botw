#include "KingSystem/Chemical/chmBodyUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmBody.h"
#include "KingSystem/Chemical/chmElementInstance.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyBox.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCylinder.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/World/worldChemicalMgr.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::chm {

void setElementBodyGroupHandler(phys::RigidBody* body, const ElementInstance* element) {
    if (element->getType() == ElementType::Air && element->get78() == 2)
        body->setSystemGroupHandler(
            world::Manager::instance()->getChemicalMgr()->getGroupHandler());
}

void setObjectBodyGroupHandler(phys::RigidBody* body, const act::Chemical* object,
                               const world::ChemicalMgr* mgr) {
    if (object->getMaterial()->attribute.ref() & 0x90040) {
        body->setSystemGroupHandler(nullptr);
        return;
    }

    if (!mgr)
        mgr = world::Manager::instance()->getChemicalMgr();
    body->setSystemGroupHandler(mgr->getGroupHandler());
}

void initElementBodyParam(phys::RigidBodyInstanceParam* param) {
    param->contact_layer = phys::ContactLayer::SensorChemicalElement;
    param->motion_type = phys::MotionType::Keyframed;
    param->toi = true;
    param->max_linear_velocity = 20000.0f;
}

void getBodyCenter(sead::Vector3f* center, phys::RigidBody* body) {
    if (auto* sphere = sead::DynamicCast<phys::SphereRigidBody>(body)) {
        sphere->getTransformedTranslate(center);
        return;
    }

    if (auto* box = sead::DynamicCast<phys::BoxRigidBody>(body)) {
        box->getTransformedTranslate(center);
        return;
    }

    if (auto* cylinder = sead::DynamicCast<phys::CylinderRigidBody>(body)) {
        sead::Vector3f a, b;
        cylinder->transformVertices(&a, &b);
        *center = (a + b) * 0.5f;
        return;
    }

    if (auto* capsule = sead::DynamicCast<phys::CapsuleRigidBody>(body)) {
        sead::Vector3f a, b;
        capsule->transformVertices(&a, &b);
        *center = (a + b) * 0.5f;
        return;
    }

    *center = body->getCenterOfMassInWorld();
}

f32 getBodyRadius(phys::RigidBody* body) {
    if (auto* sphere = sead::DynamicCast<phys::SphereRigidBody>(body))
        return sphere->getRadius();

    if (auto* cylinder = sead::DynamicCast<phys::CylinderRigidBody>(body))
        return cylinder->getRadius();

    if (auto* capsule = sead::DynamicCast<phys::CapsuleRigidBody>(body))
        return capsule->getRadius();

    return 1.0f;
}

bool isOccluded(const sead::Vector3f& start, const act::Chemical* object, const sead::Vector3f& pos,
                phys::SystemGroupHandler* handler, bool unused) {
    sead::Vector3f end = pos;
    if (object) {
        end = object->getPositionMaybe();
        if (auto* holder = object->getHolder()) {
            auto* body = sead::DynamicCast<Body>(holder);
            if (body && body->getActor())
                end = body->getActor()->get454();
        }
    }

    phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);
    query.setGroundHit(phys::GroundHit::Bomb);
    query.enableLayer(phys::ContactLayer::EntityGroundObject);
    query.enableLayer(phys::ContactLayer::EntityGround);
    query.enableLayer(phys::ContactLayer::EntityGroundSmooth);
    query.enableLayer(phys::ContactLayer::EntityTree);
    if (handler)
        query.addIgnoredGroup(handler);

    query.setStart(start);
    query.setEnd(end);
    if (query.worldRayCast(phys::ContactLayerType::Entity))
        return true;

    query.setStart(end);
    query.setEnd(start);
    return query.worldRayCast(phys::ContactLayerType::Entity);
}

bool isUnderRoof(const sead::Vector3f& pos, phys::SystemGroupHandler* handler) {
    phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);
    query.setGroundHit(phys::GroundHit::HitAll);
    query.enableLayer(phys::ContactLayer::EntityGroundObject);
    query.enableLayer(phys::ContactLayer::EntityGround);
    query.enableLayer(phys::ContactLayer::EntityGroundSmooth);

    sead::Vector3f end = pos;
    end.y += 256.0f;
    query.setStart(pos);
    query.setEnd(end);

    if (world::Manager::instance()->isAocField())
        query.setGroundHit(phys::GroundHit::MovingTrolley);

    if (handler)
        query.addIgnoredGroup(handler);

    return query.worldRayCast(phys::ContactLayerType::Entity);
}

f32 getCeilingDistance(const sead::Vector3f& pos, f32 distance) {
    const sead::Vector3f end = sead::Vector3f::ey * distance + pos;

    phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);
    query.setGroundHit(phys::GroundHit::Bomb);
    query.enableLayer(phys::ContactLayer::EntityGroundObject);
    query.enableLayer(phys::ContactLayer::EntityGround);
    query.enableLayer(phys::ContactLayer::EntityGroundSmooth);
    query.setStart(pos);
    query.setEnd(end);
    query.worldRayCast(phys::ContactLayerType::Entity);

    if (query.hasHit()) {
        sead::Vector3f hit_pos;
        query.getHitPosition(&hit_pos);
        distance = hit_pos.y - pos.y;
    }
    return distance;
}

}  // namespace ksys::chm
