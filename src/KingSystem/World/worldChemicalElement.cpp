#include "KingSystem/World/worldChemicalElement.h"
#include <aal/aalHandle.h>
#include <aal/aalShapeCapsule.h>
#include <aal/aalSoundSource.h>
#include <aal/aalSpatialCalculator.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2EventSLink.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmBodyUtil.h"
#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Chemical/chmWorld.h"
#include "KingSystem/Effect/eftGlobalActorHolder.h"
#include "KingSystem/Effect/eftUtil.h"
#include "KingSystem/Physics/RigidBody/Shape/physCapsuleShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physCylinderShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCylinder.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

namespace {

act::Actor* getGlobalActor() {
    return eft::GlobalActorHolder::instance()->getActor();
}

chm::World* getChemicalWorld() {
    return Manager::instance()->getChemicalMgr()->getWorld();
}

template <typename T>
void deleteBody(T*& body) {
    if (!body)
        return;
    if (body->isAddedToWorld())
        body->removeFromWorldImmediately();
    delete body;
    body = nullptr;
}

aal::SoundSource* getSoundSource(xlink2::HandleSLink& handle) {
    if (!xlink::isHandleActive(handle))
        return nullptr;
    auto* executor = static_cast<xlink2::EventSLink*>(handle.getEvent())->getAliveAssetExecutor();
    if (!executor)
        return nullptr;
    return reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
}

void detachShape(xlink2::HandleSLink& handle) {
    if (auto* source = getSoundSource(handle)) {
        if (auto* calculator = source->getSpatialCalculator())
            calculator->detachShape(true);
    }
}

}  // namespace

ElementSpark* createSpark(const ElementSpark::CreateArg& arg) {
    auto* world = getChemicalWorld();
    if (!world)
        return nullptr;
    return world->createElement<ElementSpark>(arg);
}

ElementSpark::ElementSpark(const CreateArg& arg, sead::Heap* heap)
    : chm::Element(CreateContext(), heap, false) {
    mArg = arg;

    chm::ElementCreateArg create_arg;
    create_arg.name = "spark";
    if (mArg.owner && mArg.owner->getChemical())
        create_arg.id = mArg.owner->getChemical()->get68();
    emit(create_arg, Manager::instance()->getChemicalWorld());
    mArg.owner = nullptr;
}

bool ElementSpark::init(const chm::ElementCreateArg& arg, sead::Heap* heap) {
    sead::Matrix34f mtx;
    mtx.makeQT(sead::Quatf(1, 0, 0, 0), mArg.pos);

    {
        phys::SphereParam param;
        param.name = "ChemicalSpark(Sphere)";
        param.contact_layer = phys::ContactLayer::SensorChemicalElement;
        param.radius = mArg.radius;
        param.motion_type = phys::MotionType::Keyframed;
        mSphereBody = phys::SphereRigidBody::make(&param, heap);
    }
    if (!mSphereBody)
        return false;

    mSphereBody->setTransform(mtx);
    setBody(mSphereBody, true);

    if (auto* actor = getGlobalActor()) {
        sead::Matrix34f effect_mtx;
        effect_mtx.makeQT(sead::Quatf(1, 0, 0, 0), mArg.pos);
        xlink::xlinkSearchAndEmit(actor, "Chemical_Flint", xlink::LinkType::Both, &mHandles);
        if (mHandles.isActive())
            mHandles.setMtx(effect_mtx);
    }
    return true;
}

ElementSpark::~ElementSpark() {
    if (mSphereBody) {
        delete mSphereBody;
        mSphereBody = nullptr;
    }
    mHandles.fade();
}

void ElementSpark::calcImpl(f32 count) {
    mArg.life_frames = sead::Mathf::clampMin(mArg.life_frames - count, 0.0f);
    if (mArg.life_frames <= 0.0f)
        sub_710127CFCC();
}

void ElementSpark::m33(bool a1, bool a2, bool a3) {
    if (mSphereBody)
        mSphereBody->setFixed(phys::Fixed(a2), phys::PreserveVelocities{true});
}

inline ElementChemiFire::ElementChemiFire(const CreateArg& arg, sead::Heap* heap)
    : chm::Element(CreateContext(), heap, true), mArg(arg) {
    chm::ElementCreateArg create_arg;
    create_arg.id = arg.id;
    create_arg.name = "chemi_fire";
    emit(create_arg, Manager::instance()->getChemicalWorld());
}

bool ElementChemiFire::init(const chm::ElementCreateArg& arg, sead::Heap* heap) {
    if (getInstance())
        getInstance()->setFireLevel(mArg.fire_level);
    setBody(mArg.body, true);
    return true;
}

void ElementChemiFire::calcImpl(f32 count) {}

void ElementChemiFire::m33(bool a1, bool a2, bool a3) {
    if (mArg.body)
        mArg.body->setFixed(phys::Fixed(a2), phys::PreserveVelocities{true});
}

FirePillar::FirePillar() = default;

FirePillar::~FirePillar() {
    deleteBody(mBody);
}

// NON_MATCHING: instruction order around the default form parameters
void FirePillar::init(const sead::Matrix34f& mtx, sead::Heap* heap, act::Actor* actor, f32 height,
                      f32 radius) {
    mActor = actor;

    phys::CapsuleParam param;
    param.vertex_a = sead::Vector3f::zero;
    param.vertex_b.setRotated(mtx, sead::Vector3f::ey * height);
    param.radius = radius;
    param.name = "FireCapsule";
    param.contact_layer = phys::ContactLayer::SensorChemicalElement;
    param.motion_type = phys::MotionType::Keyframed;
    mBody = phys::CapsuleRigidBody::make(&param, heap);
    if (!mBody)
        return;

    mMtx = mtx;
    mHeight = height;
    mRadius = radius;
    mBody->setTransform(mtx);
    if (actor && actor->getChemical())
        mId = actor->getChemical()->get68();
}

inline void FirePillar::updateEffect() {
    if (!xlink::isHandleActive(mELink))
        return;
    xlink::setELinkMtx(mELink, mMtx, {1, 1, 1});
    xlink::xlinkSetProperty(mActor, 0x19, mHeight, false);
}

// NON_MATCHING: setELinkMtx is inlined in the original
void FirePillar::setMtx(const sead::Matrix34f& mtx) {
    mMtx = mtx;
    if (auto* body = sead::DynamicCast<phys::CapsuleRigidBody>(mBody))
        body->changePositionAndRotation(mMtx);
    updateEffect();
}

// NON_MATCHING: setELinkMtx is inlined in the original
void FirePillar::setRadius(f32 radius) {
    mRadius = radius;
    if (auto* body = sead::DynamicCast<phys::CapsuleRigidBody>(mBody))
        body->setRadius(mRadius);
    updateEffect();
}

// NON_MATCHING: setELinkMtx is inlined in the original
void FirePillar::setHeight(f32 height) {
    mHeight = height;
    if (auto* body = sead::DynamicCast<phys::CapsuleRigidBody>(mBody))
        body->setVertices(sead::Vector3f::zero, sead::Vector3f::ey * mHeight);
    updateEffect();
}

// NON_MATCHING: setELinkMtx is inlined in the original
void FirePillar::activate(s32 fire_level) {
    if (!mBody)
        return;

    if (!mBody->isAddedToWorld() || mBody->isRemovingBodyFromWorld())
        mBody->addToWorld();

    if (!mElement) {
        ElementChemiFire::CreateArg arg;
        arg.body = mBody;
        arg.fire_level = fire_level;
        arg.id = mId;
        auto* world = getChemicalWorld();
        mElement = world ? world->createElement<ElementChemiFire>(arg) : nullptr;
    }

    auto* actor = mActor ? mActor : getGlobalActor();
    if (actor)
        mELink = eft::searchAndEmitELink(actor, "FirePillar");
    updateEffect();
}

void FirePillar::deactivate(bool immediately) {
    if (mElement) {
        delete mElement;
        mElement = nullptr;
    }

    if (mBody && (mBody->isAddedToWorld() || mBody->isAddingBodyToWorld())) {
        if (immediately)
            mBody->removeFromWorldAndResetLinks();
        else
            mBody->removeFromWorld();
    }

    xlink::fadeHandle(mELink);
}

inline ElementDirectionalWind::ElementDirectionalWind(const CreateArg& arg, sead::Heap* heap)
    : chm::Element(CreateContext(), heap, true), mArg(arg) {
    chm::ElementCreateArg create_arg;
    create_arg.name = "directional_wind";
    emit(create_arg, Manager::instance()->getChemicalWorld());
}

bool ElementDirectionalWind::init(const chm::ElementCreateArg& arg, sead::Heap* heap) {
    if (getInstance()) {
        getInstance()->setWindSpeed(mArg.speed);
        getInstance()->setDirection(mArg.direction);
    }
    setBody(mArg.body, true);
    return true;
}

void ElementDirectionalWind::calcImpl(f32 count) {
    if (getInstance()) {
        getInstance()->setWindSpeed(mArg.speed);
        getInstance()->setDirection(mArg.direction);
    }
}

void ElementDirectionalWind::m33(bool a1, bool a2, bool a3) {
    if (mArg.body)
        mArg.body->setFixed(phys::Fixed(a2), phys::PreserveVelocities{true});
}

f32 ElementDirectionalWind::getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                                    const act::Chemical* object) const {
    *direction = mArg.direction;
    return mArg.speed;
}

WindCapsule::WindCapsule() = default;

WindCapsule::~WindCapsule() {
    deactivate(true);
    deleteBody(mBody);
    if (mSoundShape) {
        mSoundShape->destroy();
        mSoundShape = nullptr;
    }
}

void WindCapsule::deactivate(bool immediately) {
    if (mElement) {
        delete mElement;
        mElement = nullptr;
    }

    if (mBody && (mBody->isAddedToWorld() || mBody->isAddingBodyToWorld())) {
        if (immediately)
            mBody->removeFromWorldAndResetLinks();
        else
            mBody->removeFromWorld();
    }

    xlink::fadeHandle(mELink);
    detachShape(mSLink);
    xlink::fadeHandle(mSLink);
    mFlags.reset(2);
}

bool WindCapsule::isRemovedFromWorld() const {
    return !mBody || !mBody->isAddedToWorld();
}

void WindCapsule::init(sead::Heap* heap) {
    phys::CapsuleParam param;
    const sead::Vector3f vertex_a = sead::Vector3f::zero;
    const sead::Vector3f vertex_b = sead::Vector3f::ey;
    param.vertex_a = vertex_a;
    param.vertex_b = vertex_b;
    param.radius = 4.0f;
    param.name = "WindCapsule";
    param.contact_layer = phys::ContactLayer::SensorChemicalElement;
    param.motion_type = phys::MotionType::Keyframed;
    param.enable_deactivation = false;
    param.toi = true;
    mBody = phys::CapsuleRigidBody::make(&param, heap);
    if (!mBody)
        return;

    mSoundShape = aal::ShapeCapsule::create("WindCapsule", heap);
    if (mSoundShape) {
        mSoundShape->resetFlag1();
        mSoundShape->resetFlag2();
    }
    mFlags.set(1);
}

inline void WindCapsule::updateEffect() {
    if (!xlink::isHandleActive(mELink))
        return;

    // The effect is centered and points in the direction of the Y axis.
    sead::Matrix34f mtx = mMtx;
    const auto y = mMtx.getBase(1);
    const auto z = mMtx.getBase(2);
    mtx.setBase(1, z);
    mtx.setBase(2, -y);
    mtx.setTranslation(mMtx.getBase(3) + z * mLength * 0.5f);
    xlink::setELinkMtx(mELink, mtx, {mRadius, mLength, mRadius});
}

// NON_MATCHING: setELinkMtx is inlined in the original
void WindCapsule::activate(const sead::Matrix34f& mtx, f32 length, f32 radius, f32 speed) {
    if (mFlags.isOff(2)) {
        mMtx = mtx;
        mLength = length;
        mRadius = radius;
        mSpeed = speed;
        if (mBody->isAddedToWorld())
            mBody->removeFromWorldImmediately();
        if (!mBody)
            return;

        mBody->setVertices(sead::Vector3f::zero, sead::Vector3f::ez * length);
        mBody->setRadius(radius);
        mBody->setTransform(mtx);
        mBody->addToWorld();

        if (!mElement) {
            ElementDirectionalWind::CreateArg arg;
            arg.body = mBody;
            arg.direction = mtx.getBase(2);
            arg.speed = speed;
            auto* world = getChemicalWorld();
            mElement = world ? world->createElement<ElementDirectionalWind>(arg) : nullptr;
        }

        if (!xlink::isHandleActive(mELink)) {
            if (auto* actor = getGlobalActor())
                mELink = eft::searchAndEmitELink(actor, "Chemical_Wind");
        }
        updateEffect();
    } else {
        if (!xlink::isHandleActive(mELink)) {
            if (auto* actor = getGlobalActor())
                mELink = eft::searchAndEmitELink(actor, "Chemical_Wind");
            updateEffect();
        }
        update(mtx, length, radius, speed);
    }
    mFlags.set(2);
}

inline ElementUpdraft::ElementUpdraft(const CreateArg& arg, sead::Heap* heap)
    : chm::Element(CreateContext(), heap, true), mArg(arg) {
    chm::ElementCreateArg create_arg;
    create_arg.name = "directional_wind";
    emit(create_arg, Manager::instance()->getChemicalWorld());
}

ElementUpdraft::~ElementUpdraft() {
    mIsActive = false;
    mIsEffectActive = false;
    if (xlink::isHandleActive(mELink)) {
        xlink::fadeHandle(mELink);
        mELink.reset();
    }
    detachShape(mSLink);
    xlink::fadeHandle(mSLink);
    if (mSoundShape) {
        mSoundShape->destroy();
        mSoundShape = nullptr;
    }
}

bool ElementUpdraft::init(const chm::ElementCreateArg& arg, sead::Heap* heap) {
    mIsActive = true;
    if (getInstance()) {
        getInstance()->setWindSpeed(mArg.speed);
        getInstance()->setDirection(sead::Vector3f::ey);
    }
    setBody(mArg.body, true);
    mIsEffectActive = true;

    mSoundShape = aal::ShapeCapsule::create("Updraft", heap);
    if (mSoundShape) {
        mSoundShape->resetFlag1();
        mSoundShape->resetFlag2();
    }
    return true;
}

void ElementUpdraft::calcImpl(f32 count) {
    if (getInstance())
        getInstance()->setWindSpeed(mArg.speed);

    updateEffect();

    if (mSoundShape) {
        mSoundShape->setPosition(getPosition());
        mSoundShape->setRadius(mArg.radius);
        const sead::Vector3f vector = sead::Vector3f::ey * mArg.height;
        mSoundShape->setVector(vector);
    }
    updateSound();

    _98 += count / 1000.0f;
    if (_98 > 1.0f)
        _98 -= 1.0f;
}

void ElementUpdraft::m33(bool a1, bool a2, bool a3) {
    mIsActive = !a1;
    if (mArg.body)
        mArg.body->setFixed(phys::Fixed(a2), phys::PreserveVelocities{true});
    mIsEffectActive = !a1;
    updateEffect();
    detachShape(mSLink);
    xlink::fadeHandle(mSLink);
}

UpdraftCylinder::UpdraftCylinder() = default;

UpdraftCylinder::~UpdraftCylinder() {
    deleteBody(mBody);
}

void UpdraftCylinder::init(sead::Heap* heap) {
    phys::CylinderParam param;
    const sead::Vector3f vertex_a = sead::Vector3f::zero;
    const sead::Vector3f vertex_b = sead::Vector3f::ey;
    param.vertex_a = vertex_a;
    param.vertex_b = vertex_b;
    param.radius = 4.0f;
    param.name = "Updraft";
    param.contact_layer = phys::ContactLayer::SensorChemicalElement;
    param.motion_type = phys::MotionType::Keyframed;
    mBody = phys::CylinderRigidBody::make(&param, heap);
}

bool UpdraftCylinder::activate(const sead::Vector3f& pos, f32 height, f32 radius) {
    if (mBody->isAddedToWorld())
        return false;

    f32 ceiling_distance = chm::getCeilingDistance(pos, height);
    if (ceiling_distance < height) {
        ceiling_distance -= radius;
        if (ceiling_distance < 0.0f)
            ceiling_distance = 0.0f;
    }

    if (!mBody)
        return false;

    mBody->setVertices(sead::Vector3f::ey * -radius,
                       sead::Vector3f::ey * (ceiling_distance + radius));
    mBody->setRadius(radius);
    mBody->setPosition(pos);
    mBody->addToWorld();
    mPos = pos;
    mHeight = ceiling_distance;
    mRadius = radius;

    if (!mElement) {
        ElementUpdraft::CreateArg arg;
        arg.body = mBody;
        arg.speed = 20.0f;
        arg.height = ceiling_distance;
        arg.radius = radius;
        auto* world = getChemicalWorld();
        mElement = world ? world->createElement<ElementUpdraft>(arg) : nullptr;
    }
    return true;
}

void UpdraftCylinder::deactivate() {
    if (mElement) {
        delete mElement;
        mElement = nullptr;
    }
    if (mBody && (mBody->isAddedToWorld() || mBody->isAddingBodyToWorld()))
        mBody->removeFromWorld();
}

inline ElementRadialWind::ElementRadialWind(const CreateArg& arg, sead::Heap* heap)
    : chm::Element(CreateContext(), heap, true), mArg(arg) {
    chm::ElementCreateArg create_arg;
    create_arg.name = "radial_wind";
    emit(create_arg, Manager::instance()->getChemicalWorld());
}

bool ElementRadialWind::init(const chm::ElementCreateArg& arg, sead::Heap* heap) {
    if (getInstance())
        getInstance()->setFlag100();
    setBody(mArg.body, true);
    return true;
}

void ElementRadialWind::calcImpl(f32 count) {}

void ElementRadialWind::m33(bool a1, bool a2, bool a3) {
    if (mArg.body)
        mArg.body->setFixed(phys::Fixed(a2), phys::PreserveVelocities{true});
}

f32 ElementRadialWind::getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                               const act::Chemical* object) const {
    *direction = pos - mCenter;
    const f32 distance = direction->normalize();
    const f32 t = sead::Mathf::clamp(distance / mWindRadius, 0.0f, 1.0f);
    const f32 t2 = t * t;
    const f32 rate = 1.0f - t2 * t2;
    return rate * rate * mSpeed;
}

EffectWind::EffectWind() = default;

EffectWind::~EffectWind() {
    deleteBody(mBody);
}

void EffectWind::init(sead::Heap* heap) {
    phys::SphereParam param;
    param.radius = 4.0f;
    param.contact_layer = phys::ContactLayer::SensorChemicalElement;
    param.name = "EffectWind";
    param.motion_type = phys::MotionType::Keyframed;
    mBody = phys::SphereRigidBody::make(&param, heap);
}

void EffectWind::calc() {
    if (!mBody)
        return;

    const bool is_active = mFlags.isOn(1) & !mPos.isNan() & (mSpeed > 0.0f) & (mRadius > 0.0f);
    if (is_active) {
        if (mBody->isAddedToWorld() || mBody->isAddingBodyToWorld()) {
            if (auto* body = sead::DynamicCast<phys::SphereRigidBody>(mBody)) {
                body->changePosition(mPos, phys::KeepAngularVelocity{false});
                body->setRadius(mRadius);
            }
        } else {
            if (auto* body = sead::DynamicCast<phys::SphereRigidBody>(mBody)) {
                body->setPosition(mPos);
                body->setRadius(mRadius);
            }
            mBody->addToWorld();
        }

        if (!mElement) {
            ElementRadialWind::CreateArg arg;
            arg.body = mBody;
            auto* world = getChemicalWorld();
            mElement = world ? world->createElement<ElementRadialWind>(arg) : nullptr;
        }
        if (mElement) {
            mElement->setCenter(mPos);
            mElement->setWindRadius(mRadius);
            mElement->setSpeed(mSpeed);
        }
    } else {
        if (mElement) {
            delete mElement;
            mElement = nullptr;
        }
        if (mBody->isAddedToWorld() || mBody->isAddingBodyToWorld())
            mBody->removeFromWorld();
    }
}

void EffectWind::set(const sead::Vector3f& pos, f32 radius, f32 speed) {
    mPos = pos;
    mRadius = radius;
    mSpeed = speed;
}

Tornado::Tornado() = default;

Tornado::~Tornado() {
    deleteBody(mBody);
    if (mSoundShape) {
        mSoundShape->destroy();
        mSoundShape = nullptr;
    }
}

void Tornado::init(sead::Heap* heap) {
    phys::CapsuleParam param;
    const sead::Vector3f vertex_a = sead::Vector3f::zero;
    const sead::Vector3f vertex_b = sead::Vector3f::ey;
    param.vertex_a = vertex_a;
    param.vertex_b = vertex_b;
    param.radius = 4.0f;
    param.name = "Tornado";
    param.contact_layer = phys::ContactLayer::SensorChemicalElement;
    param.motion_type = phys::MotionType::Keyframed;
    mBody = phys::CapsuleRigidBody::make(&param, heap);
    if (!mBody)
        return;

    mSoundShape = aal::ShapeCapsule::create("Updraft", heap);
    if (mSoundShape) {
        mSoundShape->resetFlag1();
        mSoundShape->resetFlag2();
    }
}

inline ElementChemiFirePlant::ElementChemiFirePlant(const CreateArg& arg, sead::Heap* heap)
    : chm::Element(CreateContext(), heap, true), mArg(arg) {
    chm::ElementCreateArg create_arg;
    create_arg.name = "chemi_fire";
    emit(create_arg, Manager::instance()->getChemicalWorld());
}

bool ElementChemiFirePlant::init(const chm::ElementCreateArg& arg, sead::Heap* heap) {
    if (getInstance())
        getInstance()->setFireLevel(2);
    setBody(mArg.body, true);
    return true;
}

void ElementChemiFirePlant::m33(bool a1, bool a2, bool a3) {
    if (mArg.body)
        mArg.body->setFixed(phys::Fixed(a2), phys::PreserveVelocities{true});
}

BurnDecorationGrasses::BurnDecorationGrasses() = default;

BurnDecorationGrasses::~BurnDecorationGrasses() {
    deleteBody(mBody);
}

void BurnDecorationGrasses::init(sead::Heap* heap) {
    phys::SphereParam param;
    param.translate = sead::Vector3f::zero;
    param.name = "BurnDecorationGrasses";
    param.radius = 1.0f;
    param.contact_layer = phys::ContactLayer::SensorChemicalElement;
    param.motion_type = phys::MotionType::Keyframed;
    mBody = phys::SphereRigidBody::make(&param, heap);
}

// NON_MATCHING: setELinkMtx is inlined in the original
bool BurnDecorationGrasses::activate(const sead::Vector3f& pos, f32 radius) {
    if (!mBody)
        return false;
    if (mBody->isAddedToWorld())
        return false;
    if (mBody->isAddingBodyToWorld())
        return false;

    mBody->setRadius(radius);
    mBody->setPosition(pos);
    mBody->addToWorld();
    mPos = pos;
    mRadius = radius;

    if (!mElement) {
        ElementChemiFirePlant::CreateArg arg;
        arg.body = mBody;
        auto* world = getChemicalWorld();
        mElement = world ? world->createElement<ElementChemiFirePlant>(arg) : nullptr;
    }

    if (auto* actor = getGlobalActor())
        mELink = eft::searchAndEmitELink(actor, "Chemical_Fire_Plant");
    if (xlink::isHandleActive(mELink)) {
        sead::Matrix34f mtx;
        mtx.makeQT(sead::Quatf(1, 0, 0, 0), mPos);
        xlink::setELinkMtx(mELink, mtx, {mRadius, mRadius, mRadius});
    }
    return true;
}

void BurnDecorationGrasses::deactivate() {
    if (mElement) {
        delete mElement;
        mElement = nullptr;
    }
    if (mBody && (mBody->isAddedToWorld() || mBody->isAddingBodyToWorld()))
        mBody->removeFromWorld();
    xlink::fadeHandle(mELink);
}

}  // namespace ksys::world
