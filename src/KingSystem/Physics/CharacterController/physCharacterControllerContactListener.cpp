#include "KingSystem/Physics/CharacterController/physCharacterControllerContactListener.h"
#include <Havok/Physics2012/Dynamics/Collide/ContactListener/hkpContactPointEvent.h>
#include <Havok/Physics2012/Dynamics/Collide/hkpResponseModifier.h>
#include <Havok/Physics2012/Dynamics/Collide/hkpSimpleConstraintContactMgr.h>
#include <Havok/Physics2012/Dynamics/Constraint/Contact/hkpContactPointProperties.h>
#include <Havok/Physics2012/Dynamics/Constraint/hkpConstraintInstance.h>
#include <Havok/Physics2012/Dynamics/Entity/hkpRigidBody.h>
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/CharacterController/physCharacterControllerRigidBody.h"
#include "KingSystem/Physics/physConversions.h"

namespace ksys::phys {

static const hkVector4f sMassScalingFactor{1.0f, 1.0f, 1.0f, 1e-6f};

CharacterControllerContactListener::CharacterControllerContactListener(
    CharacterController* controller)
    : mController(controller) {}

CharacterControllerContactListener::~CharacterControllerContactListener() = default;

void CharacterControllerContactListener::updateMassScaling(const hkpContactPointEvent& event,
                                                           RigidBody* body) {
    if (body->getHkBody()->isFixedOrKeyframed())
        return;

    if (body->getType() == RigidBody::Type::CharacterController) {
        if (!mController->getFlags118().isOn(0x400) && !mController->isFlag2On())
            return;
        auto* other = sead::DynamicCast<CharacterControllerRigidBody>(body)->getController();
        if (other->getFlags118().isOn(0x400) || other->isFlag2On())
            return;
    } else {
        if (!mController->getFlags118().isOn(0x800) && !mController->isFlag2On())
            return;
        if (body->isEntityMotionFlag100On())
            return;
    }

    auto* hk_body = mController->getControllerRigidBody()->getHkBody();
    hkpResponseModifier::setInvMassScalingForContact(
        event.m_contactMgr, hk_body, *hk_body->getSimulationIsland(), sMassScalingFactor);
}

bool CharacterControllerContactListener::disableEdgeContact(const hkpContactPointEvent& event,
                                                            const sead::Vector3f& pos,
                                                            const sead::Vector3f& normal) {
    if (_6c || !mController->isFlag800On())
        return false;

    if (sead::Mathf::abs(normal.dot(sead::Vector3f::ey)) > 0.998f &&
        sead::Vector3f::ey.dot(mController->get278()) > 0.998f) {
        const auto position =
            toVec3(mController->getControllerRigidBody()->getHkBody()->getPosition());
        const f32 radius = mController->getRadius2() - 0.01f;
        const f32 dx = pos.x - position.x;
        const f32 dz = pos.z - position.z;
        if (dx * dx + dz * dz > radius * radius) {
            event.m_contactPointProperties->m_flags |= hkContactPointMaterial::CONTACT_IS_DISABLED;

            auto* constraint = event.m_contactMgr->getConstraintInstance();
            if (constraint &&
                constraint->getData()->getType() == hkpConstraintData::CONSTRAINT_TYPE_CONTACT) {
                constraint->m_userData |= 0x10000;
            }
            return true;
        }
    }
    return false;
}

void CharacterControllerContactListener::sub_7100F66628(const sead::Vector3f& pos,
                                                        const sead::Vector3f& normal) {
    if (!mController->isFlags1400On() || _6c)
        return;

    const auto& local_foot_pos = mController->getFootPos();
    sead::Vector3f foot_pos;
    foot_pos.setRotated(mController->getRigidBody()->getRotation(), local_foot_pos);

    const sead::Vector3f diff = pos - foot_pos;
    const sead::Vector3f up = mUpDir;
    const sead::Vector3f horizontal = diff - up * up.dot(diff);
    const f32 radius = mController->getRadius1() - 0.04f;
    if (horizontal.squaredLength() > radius * radius) {
        if (normal.dot(mUpDir) < 0.09f && normal.dot(mSideDir) < 0.0f)
            _6c = true;
    }
}

void CharacterControllerContactListener::setDir(const sead::Vector3f& dir) {
    sead::Matrix34f mtx;
    mController->getTransform(&mtx);

    sead::Vector3f rotated_dir;
    rotated_dir.setRotated(mtx, dir);
    mUpDir = mtx.getBase(1);
    mSideDir.setCross(rotated_dir, mUpDir);
    mSideDir.normalize();
}

void CharacterControllerContactListener::collisionAddedCallback(const hkpCollisionEvent& event) {
    registerForEndOfStepContactPointCallbacks(event);
}

void CharacterControllerContactListener::collisionRemovedCallback(const hkpCollisionEvent& event) {
    unregisterForEndOfStepContactPointCallbacks(event);
}

void CharacterControllerContactListener::set6a(bool on) {
    _6a = on;
}

bool CharacterControllerContactListener::get6b() const {
    return _6b;
}

const sead::Vector3f& CharacterControllerContactListener::get74() const {
    return _74;
}

}  // namespace ksys::phys
