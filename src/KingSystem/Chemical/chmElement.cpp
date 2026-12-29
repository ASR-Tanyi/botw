#include "KingSystem/Chemical/chmElement.h"
#include <algorithm>
#include <cmath>
#include <gfx/seadColor.h>
#include <math/seadMathNumbers.h>
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmBody.h"
#include "KingSystem/Chemical/chmBodyUtil.h"
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Physics/RigidBody/Shape/physCylinderShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCylinder.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/World/worldChemicalMgr.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::chm {

namespace {

/// Indexed by ElementType.
const sead::Color4f sDebugColors[] = {
    {1.0f, 0.0f, 0.0f, 0.6f}, {0.0f, 0.8f, 0.4f, 0.6f}, {0.0f, 0.4f, 1.0f, 0.6f},
    {1.0f, 1.0f, 0.0f, 0.6f}, {1.0f, 1.0f, 1.0f, 0.4f}, {0.5f, 1.0f, 0.0f, 0.6f},
    {1.0f, 1.0f, 0.0f, 0.4f}, {0.0f, 0.8f, 0.4f, 0.6f}, {1.0f, 1.0f, 0.0f, 0.4f},
};

/// Indexed by ElementType.
const sead::Color4f sDebugWireColors[] = {
    {1.0f, 0.6f, 0.0f, 0.3f}, {0.0f, 1.0f, 0.6f, 0.3f}, {0.0f, 0.6f, 1.0f, 0.3f},
    {1.0f, 1.0f, 0.0f, 0.3f}, {1.0f, 1.0f, 1.0f, 0.2f}, {0.5f, 1.0f, 0.0f, 0.3f},
    {0.0f, 1.0f, 1.0f, 0.2f}, {0.0f, 1.0f, 0.6f, 0.3f}, {1.0f, 0.6f, 0.0f, 0.2f},
};

}  // namespace

void ElementUserTag::onMaxPositionExceeded(phys::RigidBody* body) {
    auto* element = mElement;
    if (!element)
        return;

    if (auto* instance = element->getInstance())
        instance->expire();
    element->onExpired();
}

void ElementUserTag::onBodyShapeChanged(phys::RigidBody* body) {
    if (mElement)
        mElement->updateRadius();
}

/// @return the radius of a sphere that has the same volume.
inline f32 Element::calcRadius() const {
    if (!mBody)
        return 1.0f;
    return std::pow(mBody->getVolume() * 3.0f / (4.0f * sead::numbers::pi_v<f32>), 1.0f / 3.0f);
}

inline void Element::updateRadius() {
    mRadius = calcRadius();
}

Element::Element(const CreateContext& context, sead::Heap* heap, bool keep_instance)
    : ElementBase(heap) {
    if (keep_instance)
        mFlags.set(8);
    mUserTag.setElement(this);
}

Element::~Element() {
    if (mFlags.isOn(8) && mInstance) {
        mInstance->requestDelete(true);
        resetInstance();
    }

    if (mBody) {
        mBody->setUserTag(nullptr);
        mBody = nullptr;
    }
    mUserTag.setElement(nullptr);
}

inline void Element::setContactInfo(phys::RigidBody* body) const {
    if (mInstance->getType() == ElementType::Water)
        body->setContactPointInfo(
            world::Manager::instance()->getChemicalMgr()->getWaterContactPoints());
    else if (mInstance->mOwner && mInstance->mOwner->_c.isOn(0x10000000))
        body->setCollisionInfo(
            world::Manager::instance()->getChemicalMgr()->getElementCollisions());
    else
        body->setContactPointInfo(
            world::Manager::instance()->getChemicalMgr()->getElementContactPoints());
}

void Element::setBody(phys::RigidBody* body, bool add_to_world) {
    if (mFlags.isOn(1))
        return;

    mBody = body;
    body->setContactLayer(phys::ContactLayer::SensorChemicalElement);
    mBody->setUserTag(&mUserTag);

    setContactInfo(body);
    setElementBodyGroupHandler(mBody, mInstance);

    if (add_to_world && !mBody->isAddedToWorld() && !mBody->isAddingBodyToWorld()) {
        mBody->addToWorld();
        System::notifyDebugMaybe(this);
    }

    preCalc();
    updateRadius();
}

void Element::setTransform(const sead::Matrix34f& mtx) {
    if (mBody)
        mBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
}

void Element::getTransform(sead::Matrix34f* mtx) const {
    if (mInstance && mBody)
        mBody->getTransform(mtx);
}

bool Element::m9() const {
    if (mInstance && mInstance->_78 == 1)
        return true;
    return false;
}

bool Element::m10() const {
    if (mBody && mBody->isAddedToWorld() && mInstance)
        return true;
    return false;
}

void Element::updateDebugColor(s32 idx) {
    if (!mBody || !mInstance || !m10())
        return;

    const sead::Color4f color = sDebugColors[u32(mInstance->getType())];
    sead::Color4f wire_color = sDebugWireColors[u32(mInstance->getType())];
    if (mInstance->mFlags.isOn(0x100))
        wire_color.a = 0.1f;
    mBody->setColor(color, &wire_color, true);
}

void Element::m12(s32 idx) {}

static phys::SystemGroupHandler* getGroupHandler(const act::Chemical* object) {
    if (!object)
        return nullptr;

    if (auto* holder = object->getHolder()) {
        if (auto* body = sead::DynamicCast<Body>(holder))
            return body->getGroupHandler();
    }
    return nullptr;
}

f32 Element::getTemperature(f32* rate, const sead::Vector3f& pos,
                            const act::Chemical* object) const {
    if (mInstance->mConfig->effect_type.ref() == 2) {
        *rate = calcDistanceRate(mBody, pos, object ? object->mRadius : 0.0f, m24());
        if (mInstance->_78 == 1) {
            auto* handler = getGroupHandler(object);
            if (isOccluded(getPosition(), object, pos, handler, false))
                *rate = 0.0f;
        }
    }

    if (world::Manager::instance() && mInstance->mConfig->attribute.ref() & 1)
        *rate = 0.0f;
    return mInstance->mTemperature;
}

f32 Element::getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                     const act::Chemical* object) const {
    *direction = sead::Vector3f::ex;

    const auto* instance = mInstance;
    switch (instance->mConfig->effect_type.ref()) {
    case 0:
        return instance->mWindSpeed;
    case 1: {
        const f32 length = instance->mDirection.length();
        if (length > 0.0f) {
            const f32 inv_length = 1.0f / length;
            direction->x = inv_length * instance->mDirection.x;
            direction->y = inv_length * instance->mDirection.y;
            direction->z = inv_length * instance->mDirection.z;
        }
        return mInstance->mWindSpeed;
    }
    case 2: {
        *direction = pos - getPosition();
        const f32 distance = direction->normalize();
        if (distance > 1.0f)
            return mInstance->mWindSpeed / (distance * distance);
        return mInstance->mWindSpeed;
    }
    default:
        return 0.0f;
    }
}

// NON_MATCHING: the order of some moves
f32 Element::getShockWave(sead::Vector3f* direction, const sead::Vector3f& pos,
                          const act::Chemical* object, f32 radius) const {
    *direction = sead::Vector3f::ex;

    if (radius <= 0.0f)
        return 0.0f;
    if (mInstance->mConfig->effect_type.ref() != 2)
        return 0.0f;

    if (mInstance->_78 == 1) {
        auto* handler = getGroupHandler(object);
        if (isOccluded(getPosition(), object, pos, handler, false))
            return 0.0f;
    }

    *direction = pos - getPosition();
    if (direction->x == 0.0f && direction->y == 0.0f && direction->z == 0.0f) {
        *direction = sead::Vector3f::ex;
        return 0.0f;
    }

    const f32 distance = std::max(direction->normalize() - radius, 1.0f);
    f32 mach = mInstance->mShockWaveSpeed;
    if (distance > 1.0f)
        mach /= distance;
    if (mach < 1.0f)
        return 0.0f;

    const f32 mach_squared = mach * mach;

    // The part of the object that is visible from the element.
    const f32 ratio =
        radius / (distance + radius) * std::sqrt(distance * (radius + radius + distance)) / radius;
    const f32 rate = radius == 0.0f ? 1.0f : ratio * ratio;

    // Mach number behind a normal shock wave.
    constexpr f32 gamma = 1.4f;
    const f32 mach_behind_squared =
        ((gamma - 1.0f) * mach_squared + 2.0f) / (2.0f * gamma * mach_squared - (gamma - 1.0f));
    return (mach - std::sqrt(std::max(mach_behind_squared, 0.0f))) * rate;
}

f32 Element::m16(const act::Chemical* object) const {
    if (!mBody)
        return 0.0f;
    if (!mInstance || !mInstance->mOwner)
        return 1.0f;
    return mInstance->mOwner->getBurnRatioMaybe();
}

f32 Element::m19(const act::Chemical* object) const {
    if (!mBody || !object->mHolder)
        return 0.0f;

    sead::Vector3f direction = getPosition() - object->getPositionMaybe();
    direction.normalize();
    const f32 area = calcProjectedArea(mBody, direction, nullptr);
    return sead::Mathf::min(area, object->mHolder->m28(direction));
}

f32 Element::getDistanceMaybe(const act::Chemical* object) const {
    auto* body = sead::DynamicCast<Body>(object->mHolder);
    return calcBodyDistance(body->mRigids(0).body, mBody);
}

f32 Element::m22() const {
    return mBody ? mBody->getVolume() : 1.0f;
}

f32 Element::m23() const {
    if (!mBody)
        return 1.0f;

    // The cross-sectional area of a sphere that has the same volume.
    constexpr f32 pi = sead::numbers::pi_v<f32>;
    const f32 radius_squared = std::pow(mBody->getVolume() * 3.0f / (4.0f * pi), 2.0f / 3.0f);
    return radius_squared * (4.0f * pi) / 4.0f;
}

void Element::onExpired() {
    if (mBody)
        mBody->removeFromWorld();
}

void Element::sub_710127CFCC() {
    mInstance->requestDelete(true);
}

void Element::onInstanceSet() {
    if (mInstance && mFlags.isOn(8))
        mInstance->mFlags.set(0x10);
}

bool Element::requestDelete() {
    System::notifyDebugMaybe(this);
    mFlags.set(1);
    mUserTag.setElement(nullptr);

    bool removed = true;
    if (mBody) {
        mBody->removeFromWorldAndResetLinks();
        if (mBody->isAddedToWorld() || mBody->isAddingBodyToWorld())
            removed = false;
    }

    const bool ok = m37() & removed;
    if (ok)
        mFlags.set(4);
    return ok;
}

void Element::onDelete() {
    System::notifyDebugMaybe(this);
    mFlags.set(1 | 2);
    mUserTag.setElement(nullptr);
    if (mBody)
        mBody->removeFromWorldImmediatelyAndResetLinks();
    m38();
}

void Element::updatePosition() {
    if (mBody)
        getBodyCenter(&mPosition, mBody);
    else
        mPosition.set(0, 0, 0);
}

void Element::calc(f32 count) {
    if (mFlags.isOff(1))
        calcImpl(count);
}

f32 Element::m7() const {
    if (!mBody)
        return 0.0f;

    sead::BoundBox3f aabb;
    mBody->getAabbInWorld(&aabb);
    return aabb.getMin().y;
}

void Element::preCalc() {
    if (mFlags.isOff(1))
        preCalcImpl();
}

// NON_MATCHING: fmin is used in one case
f32 ElementFollowBody::calcExtraRadius(const ElementInstance* instance,
                                       const SystemConfig::Element* config,
                                       const act::Chemical* owner) {
    const auto* world = world::Manager::instance()->getChemicalWorld();
    const s32 x = instance->_78;

    if (instance->mOwner && instance->mOwner->_c.isOn(0x20000000))
        return world->sub_7100D9A1B8();

    f32 radius = 0.0f;

    if (instance->mConfig->effect_type.ref() == 2 &&
        (x == 1 || instance->getType() == ElementType::Air)) {
        switch (ElementType(config->type.ref())) {
        case ElementType::Fire:
            radius = instance->mShockWaveSpeed;
            break;
        case ElementType::Air:
            if (x == 2)
                radius = world->getFireExtraRadius() + config->shock_wave_speed.ref();
            else
                radius = std::sqrt(instance->mWindSpeed);
            break;
        case ElementType::ShockWave:
            radius = instance->mShockWaveSpeed;
            break;
        default:
            break;
        }
        return radius;
    }

    f32 electricity_rate = world->getElectricityExtraRadiusRate();
    if (owner && owner->_c.isOn(0x10000000))
        electricity_rate = 5.0f;

    switch (ElementType(config->type.ref())) {
    case ElementType::Fire:
        radius = world->getFireExtraRadius();
        break;
    case ElementType::Air:
        if (x == 2)
            radius = world->getFireExtraRadius() + config->shock_wave_speed.ref();
        break;
    case ElementType::Electricity:
        radius = electricity_rate * (owner->mVoltage * 0.001f * 0.001f);
        if (radius > 5.0f)
            radius = 5.0f;
        break;
    case ElementType::ElectricLeak: {
        const f32 mega_volts = owner->mVoltage * 0.001f * 0.001f;
        radius = world->getElectricWaterExtraRadiusRate() * mega_volts;
        radius *= owner->getWetRatioMaybe();
        if (radius > 10.0f)
            radius = 10.0f;
        break;
    }
    default:
        break;
    }
    return radius;
}

ElementFollowBody::ElementFollowBody(const CreateContext& context, sead::Heap* heap)
    : Element(context, heap, false) {
    emit(*context.arg, context.world);
}

// NON_MATCHING: the null check for the holder is optimised out, block order
bool ElementFollowBody::init(const ElementCreateArg& arg, sead::Heap* heap) {
    mFixedPos = arg.position;
    System::notifyDebugMaybe(this);

    auto* owner = mInstance->mOwner;
    if (!owner) {
        mOwnBody = nullptr;
        mTargetBody = nullptr;
        return true;
    }

    auto* body = sead::DynamicCast<Body>(owner->mHolder);
    if (body->mRigids.size() <= 0) {
        mTargetBody = nullptr;
        return false;
    }

    mTargetBody = body->mRigids(0).body;
    if (!mTargetBody)
        return false;

    const s32 x = mInstance->_78;
    if ((mInstance->mOwner && mInstance->mOwner->_c.isOn(0x20000000)) ||
        (mInstance->mConfig->effect_type.ref() == 2 &&
         (x == 1 || mInstance->getType() == ElementType::Air))) {
        phys::SphereParam param;
        param.name = "chm::Element(SphereElement)";
        param.radius = mInstance->mConfig->shock_wave_speed.ref();
        param.center_of_mass = mTargetBody->getCenterOfMassInLocal();
        initElementBodyParam(&param);
        mOwnBody = phys::SphereRigidBody::make(&param, heap);
    } else {
        const auto type = mInstance->getType();
        const f32 extra_radius = calcExtraRadius(mInstance, mInstance->mConfig, owner);
        if (type == ElementType::ElectricLeak) {
            switch (mInstance->_78) {
            case 3: {
                phys::SphereParam param;
                param.name = "chm::Element(SphereElectricAir)";
                param.radius = extra_radius + owner->mRadius;
                initElementBodyParam(&param);
                mOwnBody = phys::SphereRigidBody::make(&param, heap);
                break;
            }
            case 4: {
                phys::CylinderParam param;
                param.name = "chm::Element(CylinderElectricWater)";
                param.radius = extra_radius + owner->mRadius;
                initElementBodyParam(&param);
                mOwnBody = phys::CylinderRigidBody::make(&param, heap);
                break;
            }
            default:
                return false;
            }
        } else {
            mOwnBody = createElementBody(heap, mTargetBody, extra_radius, owner->mRadius);
        }
    }

    if (!mOwnBody)
        return false;

    mOwnBody->setUserTag(&mUserTag);
    setContactInfo(mOwnBody);
    setElementBodyGroupHandler(mOwnBody, mInstance);
    const bool add_to_world = updateTransform();
    setBody(mOwnBody, add_to_world);
    body->_2bc = -1;
    return true;
}

ElementFollowBody::~ElementFollowBody() {
    System::notifyDebugMaybe(this);
    if (mOwnBody) {
        delete mOwnBody;
        mOwnBody = nullptr;
    }
    mTargetBody = nullptr;
}

void ElementFollowBody::calcImpl(f32 count) {
    if (mInstance->mFlags.isOn(4))
        mTargetBody = nullptr;

    const bool is_in_world = mOwnBody->isAddedToWorld() || mOwnBody->isAddingBodyToWorld();

    if (mTargetBody) {
        if (mTargetBody->hasFlag(phys::RigidBody::Flag::_4)) {
            System::notifyDebugMaybe(this);
            mOwnBody->removeFromWorldAndResetLinks();
            return;
        }

        if (!mTargetBody->isAddedToWorld() && !mTargetBody->isAddingBodyToWorld()) {
            if (is_in_world) {
                System::notifyDebugMaybe(this);
                mOwnBody->removeFromWorld();
            }
            return;
        }
    }

    if (!is_in_world)
        mOwnBody->addToWorld();
}

void ElementFollowBody::preCalcImpl() {
    if (mInstance->mFlags.isOn(4))
        mTargetBody = nullptr;
    else if (mTargetBody)
        updateTransform();
}

// NON_MATCHING: store order, the order of two checks
bool ElementFollowBody::updateTransform() {
    if (!mOwnBody)
        return false;

    if (mInstance->mOwner)
        updateShape();

    if (mInstance->_78 == 1) {
        System::notifyDebugMaybe(this);
        mOwnBody->setPosition(mFixedPos, phys::PropagateToLinkedMotions(true));
        return true;
    }

    if (!mTargetBody)
        return false;

    auto* linked_body = mTargetBody->getLinkedRigidBody();
    const s32 x = mInstance->_78;
    if (linked_body) {
        if (mInstance->getType() != ElementType::Fire && x != 4 &&
            mOwnBody->getLinkedRigidBody() != linked_body) {
            mOwnBody->setTransform(linked_body->getTransform(),
                                   phys::PropagateToLinkedMotions(true));
            mOwnBody->setLinkedRigidBody(linked_body);
            return true;
        }
    }

    if (!mTargetBody->isAddedToWorld() && !mTargetBody->isAddingBodyToWorld()) {
        if (x == 4)
            mOwnBody->setTransform(mTargetBody->getTransform(),
                                   phys::PropagateToLinkedMotions(true));
        else
            mOwnBody->setPosition(mTargetBody->getPosition(), phys::PropagateToLinkedMotions(true));
        return false;
    }

    if (!mTargetBody->isAddedToWorld())
        return false;

    bool flag = false;
    if (auto* owner = mInstance->mOwner) {
        if (owner->mHolder)
            flag = owner->mHolder->m13();
    }

    sead::Matrix34f mtx;
    if (x == 4)
        mtx.makeST({1, 1, 1}, mTargetBody->getPosition());
    else
        mTargetBody->getTransform(&mtx);

    f32 offset = 0.0f;
    switch (mInstance->getType()) {
    case ElementType::Fire:
        offset = world::Manager::instance()->getChemicalWorld()->getFireExtraRadius() *
                     world::Manager::instance()->getChemicalWorld()->sub_7100D9A02C() +
                 0.0f;
        break;
    case ElementType::ElectricLeak:
        mtx.makeST({1, 1, 1}, mInstance->mOwner->getPositionMaybe());
        break;
    default:
        break;
    }

    sead::Matrix34f offset_mtx;
    offset_mtx.makeT({0, offset, 0});
    mtx = offset_mtx * mtx;

    const bool is_in_world = mOwnBody->isAddedToWorld();
    if (flag)
        mOwnBody->setTransform(mtx, phys::PropagateToLinkedMotions(true));
    else if (!is_in_world)
        mOwnBody->setTransform(mtx, phys::PropagateToLinkedMotions(true));
    else
        mOwnBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
    return true;
}

void ElementFollowBody::updateShape() {
    auto* owner = mInstance->mOwner;
    const f32 radius = owner->mRadius;
    const f32 extra_radius = calcExtraRadius(mInstance, mInstance->mConfig, owner);

    const s32 x = mInstance->_78;
    if ((mInstance->mOwner && mInstance->mOwner->_c.isOn(0x20000000)) ||
        (mInstance->mConfig->effect_type.ref() == 2 &&
         (x == 1 || mInstance->getType() == ElementType::Air))) {
        if (auto* sphere = sead::DynamicCast<phys::SphereRigidBody>(mOwnBody))
            sphere->setRadius(extra_radius);
    } else if (mInstance->getType() == ElementType::ElectricLeak) {
        switch (x) {
        case 3:
            if (auto* sphere = sead::DynamicCast<phys::SphereRigidBody>(mOwnBody))
                sphere->setRadius(radius + extra_radius);
            break;
        case 4:
            if (auto* cylinder = sead::DynamicCast<phys::CylinderRigidBody>(mOwnBody)) {
                const f32 total_radius = radius + extra_radius;
                cylinder->setRadius(total_radius);
                cylinder->setVertices({0, -total_radius, 0},
                                      {0, sead::Mathf::min(owner->_cc, total_radius), 0});
            }
            break;
        default:
            break;
        }
    } else {
        updateElementBody(mOwnBody, mTargetBody, extra_radius, radius);
    }
}

void ElementFollowBody::m33(bool a1, bool a2, bool a3) {
    if (mOwnBody && mInstance->mFlags.isOn(4))
        mOwnBody->setFixed(phys::Fixed(a2), phys::PreserveVelocities(true));
}

}  // namespace ksys::chm
