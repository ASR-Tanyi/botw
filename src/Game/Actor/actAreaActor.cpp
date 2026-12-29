#include "Game/Actor/actAreaActor.h"
#include <gfx/seadColor.h>
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/Shape/physCapsuleShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physCylinderShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physPolytopeShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCylinder.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyPolytope.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace uking::act {

AreaActor::AreaActor(const CreateArg& arg) : Actor(arg) {}

ksys::act::BaseProc::PreDeletePrepareResult AreaActor::prepareForPreDelete_() {
    if (mBody) {
        mBody->removeFromWorldAndResetLinks();
        if (mBody->isAddedToWorld())
            return PreDeletePrepareResult::NotDone;
    }

    if (auto* body = getColBody()) {
        body->setCollisionInfo(nullptr);
        body->setContactPointInfo(nullptr);
    }
    return Actor::prepareForPreDelete_();
}

ksys::phys::RigidBody* AreaActor::getBody() {
    return getColBody();
}

/// Draws the body for debugging.
static void drawBody(ksys::phys::RigidBody* body) {
    const sead::Color4f color = sead::Color4f::cRed;
    const sead::Color4f color2{0.0f, 0.0f, 0.0f, 0.1f};
    body->setColor(color, &color2, true);
}

void AreaActor::onJobPush2_(ksys::act::JobType type) {
    if (type != ksys::act::JobType::PreCalc)
        return;

    deleteIfPlacementStuff();

    if (mBody) {
        mBody->setLinearVelocity(sead::Vector3f::zero);
        mBody->setAngularVelocity(sead::Vector3f::zero);
    }

    if (mMtxType == MtxType::FollowLinkedActor || mMtxType == MtxType::FollowFieldBody)
        m107();

    if (mSpecialJobTypesMaskOverride.isOnBit(0)) {
        bool is_anything_in_area = false;
        if (mCollisionInfo && !mCollisionInfo->getCollidingBodies().isEmpty())
            is_anything_in_area = true;
        else if (mContactPointInfo && mContactPointInfo->getNumContactPoints() != 0 &&
                 mContactPointInfo->begin().isValid())
            is_anything_in_area = true;

        if (is_anything_in_area) {
            const u8 previous = _88b;
            m107();
            if (previous == 0)
                _88b = 1;
        } else if (_88b != 0) {
            _88b = 0;
            m107();
        }
    } else {
        m107();
    }

    decrementSkipJobPushTimer();
    if (shouldSkipJobPush(ksys::act::JobType::PreCalc)) {
        x_14(true);
        x_16();
        auto* body = getColBody();
        if (body && mDebugDrawFlags.isOnBit(0)) {
            const sead::Color4f color = sead::Color4f::cRed;
            const sead::Color4f color2{0.0f, 0.0f, 0.0f, 0.1f};
            body->setColor(color, &color2, true);
        }
    }
}

void AreaActor::initPhysics(sead::Heap* heap) {
    switch (mShape) {
    case Shape::Sphere: {
        ksys::phys::SphereParam param;
        param.translate = sead::Vector3f::zero;
        param.radius = mScale.x;
        param.contact_layer = getContactLayer();
        param.motion_type = ksys::phys::MotionType::Keyframed;
        param.common.material = getMaterial();
        param.name = "Area";
        mBody = ksys::phys::SphereRigidBody::make(&param, heap);
        if (mBody)
            mApplyMaterialMaskFn = &AreaActor::setSphereMaterialMask;
        break;
    }
    case Shape::Box: {
        ksys::phys::PolytopeParam param;
        param.vertex_num = 8;
        param.contact_layer = getContactLayer();
        param.motion_type = ksys::phys::MotionType::Keyframed;
        param.common.material = getMaterial();
        param.name = "Area";
        auto* body = ksys::phys::PolytopeRigidBody::make(&param, heap);
        if (body) {
            const f32 x = mScale.x;
            const f32 y = mScale.y;
            const f32 z = mScale.z;
            body->setVertex(0, {-x, -y, -z});
            body->setVertex(1, {-x, -y, z});
            body->setVertex(2, {x, -y, z});
            body->setVertex(3, {x, -y, -z});
            body->setVertex(4, {-x, y, -z});
            body->setVertex(5, {-x, y, z});
            body->setVertex(6, {x, y, z});
            body->setVertex(7, {x, y, -z});
            body->updateShape();
            mBody = body;
        }
        if (mBody)
            mApplyMaterialMaskFn = &AreaActor::setPolytopeMaterialMask;
        break;
    }
    case Shape::Capsule: {
        ksys::phys::CapsuleParam param;
        param.vertex_a = -sead::Vector3f::ey * mScale.y;
        param.vertex_b = sead::Vector3f::ey * mScale.y;
        param.radius = mScale.x;
        param.contact_layer = getContactLayer();
        param.motion_type = ksys::phys::MotionType::Keyframed;
        param.common.material = getMaterial();
        param.name = "Area";
        mBody = ksys::phys::CapsuleRigidBody::make(&param, heap);
        if (mBody)
            mApplyMaterialMaskFn = &AreaActor::setCapsuleMaterialMask;
        break;
    }
    case Shape::Cylinder: {
        ksys::phys::CylinderParam param;
        param.vertex_a = -sead::Vector3f::ey * mScale.y;
        param.vertex_b = sead::Vector3f::ey * mScale.y;
        param.radius = mScale.x;
        param.contact_layer = getContactLayer();
        param.motion_type = ksys::phys::MotionType::Keyframed;
        param.common.material = getMaterial();
        param.name = "Area";
        mBody = ksys::phys::CylinderRigidBody::make(&param, heap);
        if (mBody)
            mApplyMaterialMaskFn = &AreaActor::setCylinderMaterialMask;
        break;
    }
    default:
        break;
    }

    if (mBody)
        mBody->setUserTag(&mPhysicsUserTag);
    mSetUpState = SetUpState::NotDone;
}

bool AreaActor::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    mCollisionInfo = ksys::phys::CollisionInfo::make(heap, sead::SafeString::cEmptyString);
    mContactPointInfo =
        ksys::phys::ContactPointInfo::make(heap, 0x80, sead::SafeString::cEmptyString, 0, 0, 0);
    mContactPointInfo->set30(1);
    setUpContactLayers();
    initPhysics(heap);
    return true;
}

void AreaActor::preDelete2_(const PreDeleteArg& arg) {
    mApplyMaterialMaskFn = nullptr;

    if (mBody) {
        if (mBody->isAddedToWorld())
            mBody->removeFromWorldImmediatelyAndResetLinks();
        if (mBody) {
            delete mBody;
            mBody = nullptr;
        }
    }

    if (mCollisionInfo) {
        ksys::phys::CollisionInfo::free(mCollisionInfo);
        mCollisionInfo = nullptr;
    }

    if (mContactPointInfo) {
        ksys::phys::ContactPointInfo::free(mContactPointInfo);
        mContactPointInfo = nullptr;
    }
}

void AreaActor::initMtx() {
    if (mShape == Shape::Hull) {
        mMtxType = MtxType::Static;
    } else {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireSensorBlindActor(&accessor, this);
        if (accessor.hasProc())
            mMtxType = MtxType::FollowLinkedActor;
        else
            mMtxType = getFieldBodyGroupId() == -1 ? MtxType::_3 : MtxType::FollowFieldBody;
    }

    if (mMtxType == MtxType::_3)
        mJob1.setDelegate(this, &AreaActor::job1_2);

    if (mShape == Shape::Hull) {
        if (auto* body = getColBody())
            setMtxDirect(body->getTransform());
    } else {
        sead::Matrix34f mtx;
        getHomeMtx(&mtx);
        setMtxDirect(mtx);
        if (mBody && !mBody->isAddedToWorld())
            mBody->setTransform(mMtx);
    }
}

void AreaActor::onEnterCalcInit() {
    _88b = checkLinkBasicSig();
    initMtx();
    ksys::act::sub_7100EE2258(mMapObject, false);
}

bool AreaActor::shouldInit_() {
    ksys::act::BaseProc::shouldInit_();
    mJobHandlers[int(ksys::act::JobType::Calc2)] = nullptr;
    mShape = getShape();
    mShapeScale = mScale;
    return true;
}

void AreaActor::preCalc() {
    if (!mSpecialJobTypesMaskOverride.isOnBit(0))
        notifyAreaColLinkedActors();

    if (auto* body = getColBody()) {
        if (mSetUpState != SetUpState::Done) {
            setUpColBody(body);
            setUpMaterialMask();
            mSetUpState = SetUpState::Done;
        }
        if (!body->isAddedToWorld())
            body->addToWorld();
    }

    if (mBody && !mBody->hasFlag(ksys::phys::RigidBody::Flag::IsSensor)) {
        sead::Matrix34f mtx;
        getFollowedTransform(&mtx);
        mBody->changePositionAndRotation(mtx);
    }

    if (mBody && mBody->hasFlag(ksys::phys::RigidBody::Flag::IsSensor) && mMtxType == MtxType::_3) {
        mBody->changePositionAndRotation(mMtx);
    }

    auto* body = getColBody();
    if (body && mDebugDrawFlags.isOnBit(0))
        drawBody(body);
}

static void getHomeMtx(ksys::act::ActorLinkConstDataAccess& accessor, sead::Matrix34f* mtx) {
    if (!accessor.hasProc())
        return;

    if (auto* object = accessor.getMapObject()) {
        const sead::Vector3f rotate = object->getRotate();
        const sead::Vector3f translate = object->getTranslate();
        mtx->makeRT(rotate, translate);
    } else {
        accessor.getHomeMtx(mtx);
    }
}

static inline void getRelativeMtx(sead::Matrix34f* mtx, ksys::act::ActorLinkConstDataAccess& parent,
                                  const sead::Matrix34f& parent_home, const sead::Matrix34f& home) {
    sead::Matrix34f relative;
    relative.setInverse(parent_home);
    relative.setMul(relative, home);
    mtx->setMul(parent.getActorMtx(), relative);
}

void AreaActor::getFollowedTransform(sead::Matrix34f* mtx) {
    if (!mtx)
        return;

    if (mShape == Shape::Hull) {
        if (auto* body = getColBody())
            *mtx = body->getTransform();
        return;
    }

    ksys::act::ActorLinkConstDataAccess followed_actor;
    ksys::act::acquireSensorBlindActor(&followed_actor, this);
    if (followed_actor.hasProc()) {
        sead::Matrix34f home_mtx;
        {
            ksys::act::ActorLinkConstDataAccess accessor{this};
            uking::act::getHomeMtx(accessor, &home_mtx);
        }
        sead::Matrix34f followed_home_mtx;
        uking::act::getHomeMtx(followed_actor, &followed_home_mtx);

        getRelativeMtx(mtx, followed_actor, followed_home_mtx, home_mtx);
    } else {
        getHomeMtx(mtx);
    }
}

void AreaActor::postCalc() {
    sead::Matrix34f mtx;
    getFollowedTransform(&mtx);
    setMtxDirect(mtx);
    if (mBody && mBody->hasFlag(ksys::phys::RigidBody::Flag::IsSensor))
        mBody->changePositionAndRotation(mMtx);
}

void AreaActor::m66() {
    const Shape shape = getShape();
    if (mShape != shape || mShapeScale.x != mScale.x || mShapeScale.y != mScale.y ||
        mShapeScale.z != mScale.z) {
        if (auto* heap = ksys::util::getDebugHeap()) {
            mShape = getShape();
            mShapeScale = mScale;
            mApplyMaterialMaskFn = nullptr;

            if (mBody) {
                if (mBody->isAddedToWorld())
                    mBody->removeFromWorldImmediatelyAndResetLinks();
                if (mBody) {
                    delete mBody;
                    mBody = nullptr;
                }
            }

            if (mCollisionInfo) {
                ksys::phys::CollisionInfo::free(mCollisionInfo);
                mCollisionInfo = nullptr;
            }

            if (mContactPointInfo) {
                ksys::phys::ContactPointInfo::free(mContactPointInfo);
                mContactPointInfo = nullptr;
            }

            mCollisionInfo = ksys::phys::CollisionInfo::make(heap, sead::SafeString::cEmptyString);
            mContactPointInfo = ksys::phys::ContactPointInfo::make(
                heap, 0x80, sead::SafeString::cEmptyString, 0, 0, 0);
            mContactPointInfo->set30(1);
            setUpContactLayers();
            initPhysics(heap);
            initMtx();
        }
    }
    m107();
}

static const char* sShapeNames[] = {"Sphere", "Box", "Capsule", "Cylinder", "Hull"};

AreaActor::Shape AreaActor::getShape() const {
    sead::SafeString shape;
    if (!mRootAi || !mRootAi->getMapUnitParam(&shape, "Shape"))
        shape = "Sphere";

    for (s32 i = 0; i < s32(std::size(sShapeNames)); ++i) {
        if (shape == sShapeNames[i])
            return Shape(i);
    }
    return Shape::Sphere;
}

void AreaActor::requestSetUpMaybe() {
    mSetUpState = SetUpState::NotDone;
}

void AreaActor::applyMaterialMask(const ksys::phys::MaterialMask& mask) {
    if (mApplyMaterialMaskFn == ApplyMaterialMaskFn(nullptr))
        return;
    (this->*mApplyMaterialMaskFn)(mask);
}

void AreaActor::setSphereMaterialMask(const ksys::phys::MaterialMask& mask) {
    if (auto* body = sead::DynamicCast<ksys::phys::SphereRigidBody>(mBody))
        body->setMaterialMask(mask);
}

void AreaActor::setCapsuleMaterialMask(const ksys::phys::MaterialMask& mask) {
    if (auto* body = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(mBody))
        body->setMaterialMask(mask);
}

void AreaActor::setCylinderMaterialMask(const ksys::phys::MaterialMask& mask) {
    if (auto* body = sead::DynamicCast<ksys::phys::CylinderRigidBody>(mBody))
        body->setMaterialMask(mask);
}

void AreaActor::setPolytopeMaterialMask(const ksys::phys::MaterialMask& mask) {
    if (auto* body = sead::DynamicCast<ksys::phys::PolytopeRigidBody>(mBody))
        body->setMaterialMask(mask);
}

void AreaActor::setCharacterStandingOnEnabled(bool enabled) {
    if (auto* body = getColBody())
        body->setNoCharStandingOn(!enabled);
}

bool AreaActor::isCharacterStandingOnEnabled() {
    auto* body = getColBody();
    return body && !body->hasFlag(ksys::phys::RigidBody::Flag::NoCharStandingOn);
}

ksys::phys::RigidBody* AreaActor::getColBody() {
    ksys::phys::RigidBody* body = nullptr;
    if (mShape == Shape::Hull) {
        if (auto* map_object = mMapObject) {
            if (map_object->getLinkData()) {
                const s32 num_links = map_object->getLinkData()->mLinksOther.links.size();
                for (s32 i = 0; i < num_links; ++i) {
                    const auto& link = map_object->getLinkData()->mLinksOther.links[i];
                    if (link.type != ksys::map::MapLinkDefType::AreaCol || !link.other_obj)
                        continue;

                    auto* actor = link.other_obj->tryGetActor(false);
                    if (!actor)
                        continue;

                    body = actor->findPhysicsBody("GeneralSensor", "Area_Col");
                    if (body && actor->x_20(body)) {
                        sead::FixedSafeString<128> name;
                        sead::FixedSafeString<128> unique_name;
                        ksys::act::getPlacementNameAndUniqueName(this, &name, &unique_name);
                    }
                    break;
                }
            }
        }
    } else {
        body = mBody;
    }
    return body;
}

void AreaActor::setUpColBody(ksys::phys::RigidBody* body) {
    body->setCollisionInfo(mCollisionInfo);
    body->setContactPointInfo(mContactPointInfo);
    body->updateCollidableQualityType(true);
}

void AreaActor::setUpMaterialMask() {
    applyMaterialMask(ksys::phys::MaterialMask(0u));
}

ksys::phys::ContactLayer AreaActor::getContactLayer() {
    return ksys::phys::ContactLayer::size();
}

ksys::phys::Material AreaActor::getMaterial() {
    return ksys::phys::Material::Undefined;
}

ksys::phys::CollisionInfo*
AreaActor::getCollisionInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* area = sead::DynamicCast<AreaActor>(accessor.getActor());
    return area ? area->mCollisionInfo : nullptr;
}

ksys::phys::ContactPointInfo*
AreaActor::getContactPointInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* area = sead::DynamicCast<AreaActor>(accessor.getActor());
    return area ? area->mContactPointInfo : nullptr;
}

bool AreaActor::isContactLayerRequested(const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (!ksys::act::BaseProcMgr::instance() ||
        ksys::act::BaseProcMgr::instance()->getStatus() !=
            ksys::act::BaseProcMgr::Status::ProcessingActorJobs)
        return false;
    auto* area = sead::DynamicCast<AreaActor>(accessor.getActor());
    return area && area->mIsContactLayerRequested;
}

void AreaActor::setUpContactLayers() {}

}  // namespace uking::act
