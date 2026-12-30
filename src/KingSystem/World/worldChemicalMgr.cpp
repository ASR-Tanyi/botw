#include "KingSystem/World/worldChemicalMgr.h"
#include <gsys/gsysSystemTask.h>
#include <math/seadMatrix.h>
#include <prim/seadDelegate.h>
#include <random/seadGlobalRandom.h>
#include <resource/seadResource.h>
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actClusteredRenderer.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Chemical/chmElementUserTag.h"
#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physMaterialTable.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/Utils/InitTimeInfo.h"
#include "KingSystem/World/worldChemicalElement.h"
#include "KingSystem/XLink/xlinkSystem.h"

namespace ksys::world {

struct ChemicalMgrStaticData {
    util::InitConstants init_constants;
    /// The fire that is being processed. See ChemicalMgr::onGrassBurnt and ChemicalMgr::burnGrass.
    f32 fire_radius;
    util::InitTimeInfo init_time_info;
    sead::Vector3f fire_pos{0, 0, 0};
};
static ChemicalMgrStaticData sData;
static bool sLargeFiresEnabled = true;

static void applyElectricity(const act::Chemical* from, act::Chemical* to, f32 count) {
    if (auto* element = from->getElectricity()) {
        element->applyTo(to, count, true, true, false, sead::Vector3f::zero, sead::Vector3f::ex);
    }
}

/// This was probably used for debugging.
static void checkMissingUserTags(phys::RigidBody* body_a, phys::UserTag* tag_a,
                                 phys::RigidBody* body_b, phys::UserTag* tag_b) {
    if (!tag_a)
        body_a->getPosition();
    if (!tag_b) {
        if (auto* sphere = sead::DynamicCast<phys::SphereRigidBody>(body_b)) {
            sead::Vector3f pos;
            sphere->getTransformedTranslate(&pos);
        }
    }
}

template <typename T>
void ChemicalMgr::Pool<T>::allocBuffer(s32 num, sead::Heap* heap) {
    buffer.tryAllocBuffer(num, heap);
    free_items.allocBuffer(num, heap);
    active_items.allocBuffer(num, heap);
    for (auto& item : buffer)
        free_items.pushBack(&item);
}

template <typename T>
inline void ChemicalMgr::Pool<T>::freeBuffer() {
    active_items.freeBuffer();
    free_items.freeBuffer();
    buffer.freeBuffer();
}

template <typename T>
inline T* ChemicalMgr::Pool<T>::alloc() {
    sead::ScopedLock<sead::CriticalSection> lock(&cs);
    auto* item = free_items.popBack();
    if (item)
        active_items.pushBack(item);
    return item;
}

template <typename T>
inline void ChemicalMgr::Pool<T>::free(T* item) {
    sead::ScopedLock<sead::CriticalSection> lock(&cs);
    s32 idx = 0;
    for (auto& other : active_items) {
        if (&other != item) {
            ++idx;
            continue;
        }
        active_items.erase(idx);
        free_items.pushBack(item);
        break;
    }
}

template <typename T>
inline void ChemicalMgr::Pool<T>::freeAll() {
    sead::ScopedLock<sead::CriticalSection> lock(&cs);
    for (auto& item : active_items)
        free_items.pushBack(&item);
    active_items.clear();
}

// NON_MATCHING: register allocation, order of a few stores
ChemicalMgr::ChemicalMgr() = default;

ChemicalMgr::~ChemicalMgr() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    mWorld->destroy();

    if (mObjectContactPoints) {
        phys::ContactPointInfo::free(mObjectContactPoints);
        mObjectContactPoints = nullptr;
    }
    if (mElementCollisions) {
        phys::CollisionInfo::free(mElementCollisions);
        mElementCollisions = nullptr;
    }
    if (mWaterContactPoints) {
        phys::ContactPointInfo::free(mWaterContactPoints);
        mWaterContactPoints = nullptr;
    }
    if (mElementContactPoints) {
        phys::ContactPointInfo::free(mElementContactPoints);
        mElementContactPoints = nullptr;
    }

    mPairs.clear();

    phys::System::instance()->removeSystemGroupHandler(mGroupHandler);
    mGroupHandler = nullptr;
    phys::System::instance()->removeSystemGroupHandler(mEntityGroupHandler);
    mEntityGroupHandler = nullptr;

    for (auto& fire : mGrassFires.buffer) {
        if (fire.grasses)
            delete fire.grasses;
        fire.grasses = nullptr;
    }
    for (auto& terror : mTerrors.buffer) {
        if (terror.body) {
            delete terror.body;
            terror.body = nullptr;
        }
    }
    for (auto& updraft : mUpdrafts.buffer) {
        if (updraft.cylinder)
            delete updraft.cylinder;
        updraft.cylinder = nullptr;
    }
    if (mUpdraft) {
        delete mUpdraft;
        mUpdraft = nullptr;
    }
    if (mTornado) {
        delete mTornado;
        mTornado = nullptr;
    }

    mUpdrafts.freeBuffer();
    mTerrors.freeBuffer();
    mWinds.freeBuffer();
}

static sead::DirectResource* loadSystemConfig(sead::Heap* heap) {
    res::ResourceMgrTask::DirectLoadArg arg{};
    arg.req.mPath = "Chemical/system.bchmres";
    arg.heap = heap;
    return sead::DynamicCast<sead::DirectResource>(res::ResourceMgrTask::instance()->load(arg));
}

void ChemicalMgr::init_(sead::Heap* heap) {
    if (auto* resource = loadSystemConfig(heap)) {
        chm::SystemConfig::instance()->applyResParameterArchive(
            agl::utl::ResParameterArchive(resource->getRawData()));
    }

    chm::World::InitArg world_arg;
    world_arg.config_name = "uking";
    world_arg.element_factory = this;
    mWorld = chm::World::create(world_arg, heap);

    mPairs.clear();

    mObjectContactPoints = phys::ContactPointInfo::make(heap, 0x200, "ChemicalObject", 0, 0, 0);
    mObjectContactPoints->subscribeToLayer(phys::ContactLayer(0x2c));
    mObjectContactPoints->enableAllMask2();

    mElementContactPoints = phys::ContactPointInfo::make(heap, 0x200, "ChemicalElement", 0, 0, 0);
    mElementContactPoints->subscribeToLayer(phys::ContactLayer(0x2f));
    mElementContactPoints->subscribeToLayer(phys::ContactLayer(0x29));
    mElementContactPoints->enableAllMask2();

    mElementCollisions = phys::CollisionInfo::make(heap, "ChemicalElement(Rope)");
    mElementCollisions->enableLayer(phys::ContactLayer(0x2f));
    mElementCollisions->enableLayer(phys::ContactLayer(0x29));

    mWaterContactPoints =
        phys::ContactPointInfo::make(heap, 0x80, "ChemicalElement(WaterObj)", 0, 0, 0);
    mWaterContactPoints->subscribeToLayer(phys::ContactLayer(0x2f));
    mWaterContactPoints->subscribeToLayer(phys::ContactLayer(0x29));

    mGroupHandler = phys::System::instance()->addSystemGroupHandler(phys::ContactLayerType::Sensor);
    mEntityGroupHandler =
        phys::System::instance()->addSystemGroupHandler(phys::ContactLayerType::Entity);

    mUpdrafts.allocBuffer(10, heap);
    for (auto it = mUpdrafts.buffer.begin(), end = mUpdrafts.buffer.end(); it != end; ++it) {
        it->cylinder = new (heap) UpdraftCylinder;
        it->pos = sead::Vector3f::zero;
        it->radius = 1.0f;
        it->cylinder->init(heap);
    }
    mUpdraft = new (heap) UpdraftCylinder;
    mUpdraft->init(heap);

    mTerrors.allocBuffer(10, heap);
    for (auto& terror : mTerrors.buffer) {
        phys::SphereParam param;
        param.name = "ChemicalTerror";
        param.contact_layer = phys::ContactLayer(0x2a);
        param.radius = 1.0f;
        param.motion_type = phys::MotionType::Keyframed;
        terror.body = phys::SphereRigidBody::make(&param, heap);
        terror.radius = 1.0f;
        terror.pos = sead::Vector3f::zero;
        terror.user_tag.mTypeMask.set(4);
        terror.user_tag.mSource.setLevel(2, 4.0f);
        terror.user_tag.mSource._3c.set(0x20);
        terror.user_tag.mSource._40.set(0x20000);
        terror.user_tag.mSource.setFlag(3, true);
        terror.body->setUserTag(&terror.user_tag);
    }

    mGrassFires.allocBuffer(64, heap);
    for (auto& fire : mGrassFires.buffer) {
        fire.grasses = new (heap) BurnDecorationGrasses;
        fire.pos = sead::Vector3f::zero;
        fire.grass_pos = sead::Vector3f::zero;
        fire.radius = 1.0f;
        fire.grasses->init(heap);
    }

    mFarObjMgr.init(heap, this);
    mHotWaterSubMaterial =
        phys::MaterialMask::getSubMaterialIdx(phys::Material::Water, "Water_Hot");

    mTornado = new (heap) Tornado;
    mTornado->init(heap);

    mWinds.allocBuffer(16, heap);
    for (auto& wind : mWinds.buffer)
        wind.init(heap);
}

void ChemicalMgr::initBeforeStageGen() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    mFarObjMgr.releaseAll();
    mWorld->resetObjects();
    mPairs.clear();
    reset();
}

void ChemicalMgr::sub_71010CB5C0() {
    if (mWorld)
        mWorld->updateObjectsFromEnv();

    if (tera::System::instance() && tera::System::instance()->checkFlag2() &&
        mDebugFlags.isOnBit(2)) {
        tera::System::instance()->getGrass()->updateFire();
    }

    reset();

    sead::ScopedLock<sead::CriticalSection> lock(&mGrassCS);
    for (auto it = mGrassFires.active_items.begin(), end = mGrassFires.active_items.end();
         it != end; ++it) {
        it->grasses->deactivate();
        auto* placement_mgr = map::PlacementMgr::instance();
        if (placement_mgr && !placement_mgr->isFlag2On()) {
            sData.fire_pos = it->grass_pos;
            sead::Delegate1R<ChemicalMgr, const act::ClusteredObject*, bool> callback(
                this, &ChemicalMgr::onGrassBurnt);
            placement_mgr->setClusteredObjectsVisible(it->grass_pos, 0.01f, false, &callback);
        }
    }
    mGrassFires.freeAll();
}

bool ChemicalMgr::onGrassBurnt(const act::ClusteredObject* object) {
    if (!act::InfoData::instance()->hasTag(object->name.cstr(), 0xe91ea5f6) || !object->visible ||
        !(sData.fire_pos == object->pos)) {
        return false;
    }

    if (object->_78) {
        const sead::Vector3f half_size = (object->aabb.getMax() - object->aabb.getMin()) * 0.5f;
        const f32 radius = half_size.length();
        sead::Matrix34f mtx;
        mtx.makeS(radius, radius, radius);
        mtx.setTranslation(object->pos);
        xlink::System::instance()->sub_7101240634(object->_78, mtx, true);
    }
    return true;
}

void ChemicalMgr::reset() {
    for (auto& updraft : mUpdrafts.active_items)
        updraft.cylinder->deactivate();
    mUpdrafts.freeAll();

    for (auto& terror : mTerrors.active_items)
        terror.body->removeFromWorld();
    mTerrors.freeAll();
}

void ChemicalMgr::unload2() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    act::ActorLinkConstDataAccess accessor;
    act::acquireActor(&mActorLink, &accessor);
    if (accessor.isStateCalc())
        accessor.sleep(act::BaseProc::SleepWakeReason::_0);

    mFarObjMgr.releaseAll2();
    mPairs.clear();

    if (mWorld) {
        if (tera::System::instance() && tera::System::instance()->checkFlag2())
            tera::System::instance()->getGrass()->clearFire();
        reset();
        mWorld->clear();
    }
}

void ChemicalMgr::removeGrassFire(const sead::Vector3f& pos) {
    sead::ScopedLock<sead::CriticalSection> lock(&mGrassCS);

    for (auto it = mGrassFires.active_items.begin(), end = mGrassFires.active_items.end();
         it != end; ++it) {
        if (it->grass_pos == pos) {
            it->grasses->deactivate();
            mGrassFires.free(&*it);
            break;
        }
    }
}

// NON_MATCHING: the loop exits are merged differently
bool ChemicalMgr::sub_71010CB9B4(bool* is_near_lightning, const map::Object* obj, act::Actor* actor,
                                 bool use_lock) {
    *is_near_lightning = false;

    if (mDebugFlags.isOnBit(11) || !act::InfoData::instance() || !mWorld)
        return false;

    const auto& translate = obj->getTranslate();
    const sead::Vector3f pos(translate.x, translate.y, translate.z);
    if ((mWorld->getFlags().isOnBit(4) && mWorld->get17c() != sead::Vector3f(0, 0, 0) &&
         sead::Mathf::square(pos.x - mWorld->get17c().x) +
                 sead::Mathf::square(pos.z - mWorld->get17c().z) <
             256.0f) ||
        (mWorld->getFlags().isOnBit(6) && mWorld->get188() != sead::Vector3f(0, 0, 0) &&
         sead::Mathf::square(pos.x - mWorld->get188().x) +
                 sead::Mathf::square(pos.z - mWorld->get188().z) <
             256.0f)) {
        mWorld->nullsub_3809(pos);
        *is_near_lightning = true;
        return true;
    }
    if (isNearConductor(obj, pos))
        return true;

    if (actor) {
        if (mWorld->getNumElements(4) != 0 && !actor->getChemical()) {
            if (!act::InfoData::instance()->hasTag(obj->getUnitConfigName(), 0x170cf1e2))
                return false;
        } else if (!actor->getChemical()) {
            return false;
        }
    }

    sead::Vector3f element_pos;
    f32 radius;
    bool active;
    for (s32 i = 0; i < 0x1000; ++i) {
        radius = 0.0f;
        active = false;
        const bool exists = use_lock ?
                                mWorld->getElementInfoWithLock(&element_pos, &radius, &active, i) :
                                mWorld->getElementInfo(&element_pos, &radius, &active, i);
        if (!exists)
            break;
        if (!active)
            continue;

        radius += 1.0f;
        const f32 dx = pos.x - element_pos.x;
        const f32 dz = pos.z - element_pos.z;
        if (dx * dx + dz * dz < radius * radius)
            return true;
    }
    return false;
}

// NON_MATCHING: the loop exits are merged differently
bool ChemicalMgr::isNearConductor(const map::Object* obj, const sead::Vector3f& pos) const {
    if (mWorld->getNumConductors() < 1)
        return false;

    const bool ignore_flagged =
        act::InfoData::instance()->hasTag(obj->getUnitConfigName(), 0x170cf1e2);
    for (s32 i = 0; i < mWorld->getNumConductors(); ++i) {
        if (ignore_flagged && mWorld->getConductorFlag(i))
            continue;
        const f32 dx = pos.x - mWorld->getConductorPos(i).x;
        const f32 dz = pos.z - mWorld->getConductorPos(i).z;
        if (dx * dx + dz * dz < 25.0f)
            return true;
    }
    return false;
}

void ChemicalMgr::onActorCreated(act::Actor* actor) {
    mFarObjMgr.onActorCreated(actor);
}

void ChemicalMgr::onActorDeleted(act::Actor* actor) {
    mFarObjMgr.onActorDeleted(actor);
}

void ChemicalMgr::sub_71010CBDCC(const act::Chemical* object, const act::Chemical* other, u8 type) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (mPairs.isFull())
        return;

    for (auto& pair : mPairs) {
        if (pair.getA() == object && pair.getB() == other && pair.getType() == type)
            return;
    }

    mPairs.emplaceBack()->set(const_cast<act::Chemical*>(object), const_cast<act::Chemical*>(other),
                              type);
}

// NON_MATCHING: the loop variable is kept as a list node
void ChemicalMgr::removeObject(const act::Chemical* object) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (auto it = mPairs.begin(), end = mPairs.end(); it != end;) {
        auto* pair = &*it;
        ++it;
        if (pair->getA() == object || pair->getB() == object)
            mPairs.erase(pair);
    }
}

chm::ElementBase* ChemicalMgr::create(const chm::ElementCreateArg& arg) {
    if (!mWorld)
        return nullptr;
    return mWorld->createElement<chm::ElementFollowBody>(chm::Element::CreateContext(&arg, mWorld));
}

void ChemicalMgr::m3(const sead::Vector3f& pos) {
    act::ActorLinkConstDataAccess accessor;
    act::acquireActor(&mActorLink, &accessor);

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    mtx.setTranslation(pos);
    accessor.setProperties(mtx, nullptr, nullptr, nullptr, false, 0, -1);
}

void ChemicalMgr::m4(const sead::Vector3f& pos, f32 a) {
    _b10 = 0;
}

bool ChemicalMgr::sub_71010CC24C() const {
    return _b10 < 10;
}

EffectWind* ChemicalMgr::allocEffectWind() {
    return mWinds.alloc();
}

bool ChemicalMgr::freeEffectWind(EffectWind* wind) {
    wind->disable();
    mWinds.free(wind);
    return true;
}

void ChemicalMgr::updateWindSpeed(const sead::Vector3f& direction, f32* speed,
                                  const chm::ElementInstance* element,
                                  const act::Chemical* object) const {
    if (!element || !object)
        return;

    const auto* wind = sead::DynamicCast<const chm::Element>(element->getElement());
    const auto* body = sead::DynamicCast<const chm::Body>(object->getHolder());
    if (!wind || !body)
        return;

    auto* wind_body = wind->getBody();
    if (!wind_body || !body->getRigidBody())
        return;

    sead::BoundBox3f wind_aabb;
    wind_body->getAabbInWorld(&wind_aabb);
    sead::BoundBox3f object_aabb;
    body->getRigidBody()->getAabbInWorld(&object_aabb);

    const f32 depth = sead::Mathf::clamp(wind_aabb.getMax().y - object_aabb.getMin().y, 0.0f, 2.0f);
    const f32 ratio = depth * 0.5f;
    const f32 time = mTime * 3.0f;
    const f32 wave = std::sin(time * 3.0f) * std::sin(time * 50.0f) * std::sin(time * 7.0f) + 2.0f;
    *speed *= std::pow(ratio, sead::Mathf::abs(wave));
}

void ChemicalMgr::calc() {
    if (gsys::SystemTask::instance()->isPaused())
        return;
    if (mWorld && !mWorld->getFlags().isOnBit(21))
        return;

    const f32 count = VFR::instance() ? VFR::instance()->getDeltaFrame() : 1.0f;
    mTime += count / 1000.0f;

    calcObjectContacts();
    calcPairs(count);
    calcElementContacts(count);
    calcWaterContacts(count);
    calcGrass();
    if (tera::System::instance() && tera::System::instance()->checkFlag2() &&
        mDebugFlags.isOnBit(2)) {
        tera::System::instance()->getGrass()->calcFire();
    }
    calcFires();

    for (auto& wind : mWinds.buffer)
        wind.calc();

    if (_b10 != 0xff)
        ++_b10;
}

void ChemicalMgr::calcObjectContacts() {
    if (!mObjectContactPoints || mObjectContactPoints->getNumContactPoints() == 0 ||
        !mObjectContactPoints->begin().isValid()) {
        return;
    }

    for (auto it = mObjectContactPoints->begin(), end = mObjectContactPoints->end(); it != end;
         ++it) {
        auto* body_a = (*it)->body_a;
        auto* body_b = (*it)->body_b;
        if (!body_a || !body_b)
            continue;
        auto* tag = body_a->getUserTag();
        if (!tag)
            continue;

        const auto material = (*it)->material_mask_b.getData();
        auto* objects = getObjects(tag);
        if (!objects)
            continue;

        const sead::Vector3f normal = (*it)->separating_normal;
        const f32 distance = (*it)->separating_distance;
        const f32 depth = distance < -0.0f ? -distance : distance;

        bool is_deep = false;
        if (auto* object = objects->getObject(0)) {
            if (depth > object->getRadius() * 3.0f) {
                if (mDebugFlags.isOnBit(22))
                    object->getPositionMaybe();
                is_deep = true;
            } else {
                sead::BoundBox3f aabb;
                body_a->getAabbInLocal(&aabb);
                const sead::Vector3f size = aabb.getMax() - aabb.getMin();
                sead::Matrix34f mtx;
                body_a->getTransform(&mtx);

                f32 thickness = 0.0f;
                thickness += sead::Mathf::abs(size.x * normal.dot(mtx.getBase(0)));
                thickness += sead::Mathf::abs(size.y * normal.dot(mtx.getBase(1)));
                thickness += sead::Mathf::abs(size.z * normal.dot(mtx.getBase(2)));
                const f32 ratio = sead::Mathf::clamp(depth / thickness, 0.0f, 1.0f);
                is_deep = ratio > 0.55f;

                if (mDebugFlags.isOnBit(22)) {
                    object->getPositionMaybe();
                    object->getPositionMaybe();
                    object->getPositionMaybe();
                    object->getPositionMaybe();
                    mtx.setTranslation(object->getPositionMaybe());
                    mtx.scaleBases(size.x, size.y, size.z);
                    it.getPointPosition(phys::ContactPointInfo::Iterator::Point::BodyA);
                    it.getPointPosition(phys::ContactPointInfo::Iterator::Point::BodyB);
                    it.getPointPosition(phys::ContactPointInfo::Iterator::Point::Midpoint);
                }
            }
        }

        const s32 num = objects->getNumObjects();
        if (num < 1)
            continue;
        const u32 unk = material.unk20.Value();
        const u16 flag = unk < 3 || unk > 4 ? 0xc0 : 0x80;
        if (!is_deep)
            continue;
        for (s32 i = 0; i < num; ++i)
            objects->getObject(i)->setFlagsBC(flag);
    }
}

void ChemicalMgr::calcFarObjs() {
    mFarObjMgr.calc();
}

void ChemicalMgr::calcPairs(f32 count) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    mNumPairs = 0;
    for (auto& pair : mPairs) {
        ++mNumPairs;
        auto* a = pair.getA();
        auto* b = pair.getB();
        const u8 type = pair.getType();

        if (mDebugFlags.isOnBit(20)) {
            a->getPositionMaybe();
            b->getPositionMaybe();
            a->getHolder()->getName().cstr();
            b->getHolder()->getName().cstr();
        }

        if (type == 4)
            continue;

        if (type == 5) {
            applyElectricity(a, b, count);
            applyElectricity(b, a, count);
            continue;
        }

        const auto apply = [&](chm::ElementInstance* element) {
            if (element) {
                element->applyTo(b, count, true, false, true, sead::Vector3f::zero,
                                 sead::Vector3f::ex);
            }
        };
        apply(a->mFire);
        apply(a->mExplosion0);
        apply(a->mExplosion1);
        apply(a->mElectricity);
        apply(a->_1f0);
        apply(a->_1f8);
        apply(a->mIceMagic);
    }
}

void ChemicalMgr::calcElectricPairs() {
    calcElectricPairs(VFR::instance() ? VFR::instance()->getDeltaFrame() : 1.0f);
}

void ChemicalMgr::calcElectricPairs(f32 count) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (auto& pair : mPairs) {
        ++mNumPairs;
        auto* a = pair.getA();
        auto* b = pair.getB();
        const u8 type = pair.getType();

        if (mDebugFlags.isOnBit(20)) {
            a->getPositionMaybe();
            b->getPositionMaybe();
            a->getHolder()->getName().cstr();
            b->getHolder()->getName().cstr();
        }

        if (type == 4) {
            applyElectricity(a, b, count);
            applyElectricity(b, a, count);
        }
    }
    mPairs.clear();
}

// NON_MATCHING: register allocation
void ChemicalMgr::calcElementContacts(f32 count) {
    mNumContacts = 0;
    mNumElementContacts = 0;
    mNumObjectContacts = 0;

    if (mElementContactPoints && mElementContactPoints->getNumContactPoints() != 0 &&
        mElementContactPoints->begin().isValid()) {
        for (auto it = mElementContactPoints->begin(), end = mElementContactPoints->end();
             it != end; ++it) {
            ++mNumContacts;
            auto* body_a = (*it)->body_a;
            auto* body_b = (*it)->body_b;
            if (!body_a || !body_b)
                continue;

            auto* tag_a = body_a->getUserTag();
            auto* tag_b = body_b->getUserTag();
            if (!tag_a || !tag_b) {
                checkMissingUserTags(body_a, tag_a, body_b, tag_b);
                continue;
            }

            auto* element_tag = sead::DynamicCast<chm::ElementUserTag>(tag_a);
            if (!element_tag)
                continue;
            auto* element = element_tag->getInstance();
            if (!element)
                continue;

            if (auto* other_tag = sead::DynamicCast<chm::ElementUserTag>(tag_b)) {
                auto* other = other_tag->getInstance();
                if (element < other) {
                    element->applyElement(other, count);
                    ++mNumElementContacts;
                }
                continue;
            }

            auto* objects = getObjects(tag_b);
            if (!objects)
                continue;

            for (s32 i = 0, num = objects->getNumObjects(); i < num; ++i) {
                auto* object = objects->getBodyUnsafe(i).getObject();
                const bool has_body = objects->hasRigidBody(body_b, i);
                if (object == element->getOwner() || !has_body)
                    continue;
                element->applyTo(object, count, false, false, false, sead::Vector3f::zero,
                                 sead::Vector3f::ex);
                ++mNumObjectContacts;
            }
        }
    }

    if (mElementCollisions && !mElementCollisions->getCollidingBodies().isEmpty()) {
        for (auto& bodies : *mElementCollisions) {
            ++mNumContacts;
            auto* body_a = bodies.bodies[0];
            auto* body_b = bodies.bodies[1];
            if (!body_a || !body_b)
                continue;

            auto* tag_a = body_a->getUserTag();
            auto* tag_b = body_b->getUserTag();
            if (!tag_a || !tag_b) {
                checkMissingUserTags(body_a, tag_a, body_b, tag_b);
                continue;
            }

            auto* element_tag = sead::DynamicCast<chm::ElementUserTag>(tag_a);
            if (!element_tag)
                continue;
            auto* element = element_tag->getInstance();
            if (!element)
                continue;
            auto* objects = getObjects(tag_b);
            if (!objects)
                continue;

            for (s32 i = 0, num = objects->getNumObjects(); i < num; ++i) {
                auto* object = objects->getBodyUnsafe(i).getObject();
                if (object == element->getOwner())
                    continue;

                if (object->getFlagsC().isOnBit(28)) {
                    if (!objects->getBodyUnsafe(i).isMainRigidBody(body_b))
                        continue;
                } else if (!objects->hasRigidBody(body_b, i)) {
                    continue;
                }

                element->applyTo(object, count, false, false, false, sead::Vector3f::zero,
                                 sead::Vector3f::ex);
                ++mNumObjectContacts;
                break;
            }
        }
    }
}

void ChemicalMgr::calcWaterContacts(f32 count) {
    if (!mWaterContactPoints || mWaterContactPoints->getNumContactPoints() == 0 ||
        !mWaterContactPoints->begin().isValid()) {
        return;
    }

    for (auto it = mWaterContactPoints->begin(), end = mWaterContactPoints->end(); it != end;
         ++it) {
        auto* body_a = (*it)->body_a;
        auto* body_b = (*it)->body_b;
        if (!body_a || !body_b)
            continue;

        auto* tag_a = body_a->getUserTag();
        auto* tag_b = body_b->getUserTag();
        if (!tag_a || !tag_b)
            continue;

        auto* element_tag = sead::DynamicCast<chm::ElementUserTag>(tag_a);
        if (!element_tag)
            continue;
        auto* element = element_tag->getInstance();
        if (!element)
            continue;

        if (auto* other_tag = sead::DynamicCast<chm::ElementUserTag>(tag_b)) {
            if (!other_tag->getElement())
                continue;
            auto* other = other_tag->getElement()->getInstance();
            if (element < other) {
                element->applyElement(other, count);
                ++mNumElementContacts;
            }
            continue;
        }

        auto* objects = getObjects(tag_b);
        if (!objects)
            continue;

        for (s32 i = 0, num = objects->getNumObjects(); i < num; ++i) {
            auto* object = objects->getBodyUnsafe(i).getObject();
            const bool has_body = objects->hasRigidBody(body_b, i);
            if (object == element->getOwner() || !has_body)
                continue;
            const auto pos = it.getPointPosition(phys::ContactPointInfo::Iterator::Point::BodyB);
            element->applyTo(object, count, false, false, false, pos, (*it)->separating_normal);
            ++mNumObjectContacts;
        }
    }
}

// NON_MATCHING: register allocation of a temporary
void ChemicalMgr::calcGrass() {
    mNumGrassElements = 0;
    _da6 = 0;

    auto* placement_mgr = map::PlacementMgr::instance();
    if (!placement_mgr || placement_mgr->isFlag2On())
        return;
    auto* scene = placement_mgr->getTeraScene();
    if (!scene)
        return;
    if (tera::System::instance() && !tera::System::instance()->checkFlag2())
        return;
    if (!mDebugFlags.isOnBit(2))
        return;

    auto* grass = tera::System::instance()->getGrass()->getElementMgr();
    // Not all fires are processed if there are too many of them.
    const f32 rate = mWorld->get270() >= 6 ? 1.0f / mWorld->get270() : 1.0f;

    for (auto& instance : mWorld->getElements()) {
        if (!instance.getElement())
            continue;
        if (instance.getType() == chm::ElementType::Air && instance.get78() == 2)
            continue;
        if (rate < 1.0f && instance.get78() == 1 && instance.getType() == chm::ElementType::Fire &&
            sead::GlobalRandom::instance()->getF32() > rate) {
            continue;
        }

        auto* element = sead::DynamicCast<chm::ElementBase>(instance.getElement());
        if (!element || !element->m10())
            continue;

        const auto& element_pos = element->getPosition();
        const sead::Vector2f pos{element_pos.x, element_pos.z};
        const f32 bottom = element->m7();

        switch (instance.getType()) {
        case chm::ElementType::Fire:
        case chm::ElementType::Water:
        case chm::ElementType::Air:
        case chm::ElementType::ShockWave:
        case chm::ElementType::IceMagic: {
            f32 height = 0.0f;
            if (tera::calcTerrainHeight(&height, pos, scene) && height + 3.0f > bottom) {
                grass->applyElement(&instance);
                ++mNumGrassElements;
            }
            break;
        }
        default:
            break;
        }
    }
}

bool ChemicalMgr::isLargeFire(const chm::ElementInstance* element) {
    if (!sLargeFiresEnabled)
        return false;
    if (!element || !StageInfo::sIsNotDebugStageAndNotDungeon || !element->getElement() ||
        element->getType() != chm::ElementType::Fire) {
        return false;
    }

    if (element->getOwner() && element->getOwner()->hasMaterialAttribute(0x1000000))
        return true;
    if (element->getElement()->m24() < 0.8f)
        return false;

    if (auto* owner = element->getOwner()) {
        if (owner->hasMaterialAttribute(0x4004000))
            return false;
        if (owner->getFlagsC().isOnBit(28) || owner->hasMaterialAttribute(0x130000))
            return false;
        auto* body = sead::DynamicCast<chm::Body>(owner->getHolder());
        if (body && body->isFlag4000Set())
            return false;
    } else if (!sead::DynamicCast<chm::ElementFollowBody>(element->getElement())) {
        return false;
    }

    return element->getConfig()->name.ref() != "FirePillar";
}

static bool isFire(const chm::ElementInstance* element) {
    if (!element || element->getType() != chm::ElementType::Fire || !element->getElement())
        return false;
    if (element->getElement()->m24() < 0.5f)
        return false;
    return true;
}

template <typename T>
static bool isCloseToAny(const sead::PtrArray<T>& items, const sead::Vector3f& pos) {
    for (auto it = items.begin(), end = items.end(); it != end; ++it) {
        if ((it->pos - pos).length() < it->radius + 1.0f)
            return true;
    }
    return false;
}

// NON_MATCHING: register allocation, inverted conditions in the loop over the elements
void ChemicalMgr::calcFires() {
    if (!mWorld)
        return;

    sLargeFiresEnabled = mDebugFlags.isOnBit(3);
    const f32 rate = mWorld->getFlags().isOn(0x180000) ? 0.0f : 1.0f;
    auto* awareness = act::Awareness::instance();

    if (awareness) {
        for (auto it = mTerrors.active_items.begin(), end = mTerrors.active_items.end(); it != end;
             ++it) {
            auto* terror = &*it;
            if (!terror->_8c)
                continue;
            Timer::update(&terror->timer.value, rate);
            if (it->timer.value > 105.0f) {
                it->body->removeFromWorld();
                mTerrors.free(terror);
                break;
            }
        }
    }

    auto* element = mWorld->getElement(mElementIdx);
    if (!element) {
        mElementIdx = 0;
        return;
    }
    if (!element->getElement() || !element->getElement()->m10())
        return;

    const bool is_large_fire = isLargeFire(element);
    const bool is_fire = isFire(element);
    const bool is_strong = is_large_fire && element->getOwner() &&
                           element->getOwner()->hasMaterialAttribute(0x1000000);

    sead::Vector3f pos = sead::Vector3f::zero;
    f32 radius = 0.0f;
    if (element->getElement()) {
        radius = element->getElement()->m24();
        pos = element->getElement()->getPosition();
    }

    Updraft* updraft = nullptr;
    if (mUpdrafts.active_items.size() > mUpdraftIdx)
        updraft = mUpdrafts.active_items[mUpdraftIdx];
    else
        mUpdraftIdx = -1;

    Terror* terror = nullptr;
    if (mTerrors.active_items.size() > mTerrorIdx)
        terror = mTerrors.active_items[mTerrorIdx];
    else
        mTerrorIdx = -1;

    s32 num_large_fires = 0;
    s32 num_fires = 0;
    s32 num_updraft_fires = 0;
    s32 num_terror_fires = 0;
    for (auto& other : mWorld->getElements()) {
        if (!other.getElement() || !other.getElement()->m10())
            continue;

        const bool is_other_large = isLargeFire(&other);
        const bool is_other_fire = isFire(&other);
        if (!is_other_large && !is_other_fire)
            continue;

        const sead::Vector3f other_pos = other.getElement()->getPosition();
        const f32 other_radius = other.getElement()->m24();

        const auto is_touching = [&] {
            return (pos - other_pos).length() - radius - other_radius < 1.0f;
        };
        const bool are_both_large = is_large_fire && is_other_large;
        if (element != &other && are_both_large)
            num_large_fires += is_touching();
        const bool are_both_fires = is_fire && is_other_fire;
        if (element != &other && are_both_fires)
            num_fires += is_touching();
        if (updraft) {
            const sead::Vector2f diff{updraft->pos.x - other_pos.x, updraft->pos.z - other_pos.z};
            if (diff.length() - other_radius < 4.0f) {
                ++num_updraft_fires;
                if (other.getOwner() && other.getOwner()->hasMaterialAttribute(0x1000000))
                    num_updraft_fires += 3;
            }
        }
        if (terror) {
            const sead::Vector2f diff{terror->pos.x - other_pos.x, terror->pos.z - other_pos.z};
            if (diff.length() - other_radius < 4.0f)
                ++num_terror_fires;
        }
    }

    if (updraft && num_updraft_fires < 3) {
        updraft->cylinder->deactivate();
        mUpdrafts.free(updraft);
    }

    if ((is_strong || num_large_fires > 2) && !isCloseToAny(mUpdrafts.active_items, pos)) {
        if (auto* new_updraft = mUpdrafts.alloc()) {
            if (new_updraft->cylinder->activate(pos, mWorld->sub_7100D9A1AC(), 4.0f)) {
                new_updraft->pos = pos;
                new_updraft->radius = 4.0f;
            } else {
                mUpdrafts.free(new_updraft);
            }
        }
    }

    if (awareness) {
        if (terror && num_terror_fires < 3)
            terror->_8c = true;

        if (num_fires > 2 && !isCloseToAny(mTerrors.active_items, pos)) {
            if (auto* new_terror = mTerrors.alloc()) {
                if (new_terror->body->isAddedToWorld()) {
                    awareness->removeLink2(new_terror->body);
                    new_terror->body->removeFromWorld();
                    mTerrors.free(new_terror);
                } else {
                    const bool is_deep =
                        element->getOwner() && element->getOwner()->checkFlagsBC(0x300);
                    new_terror->pos = pos;
                    new_terror->radius = is_deep ? 5.0f : 10.0f;
                    new_terror->_8c = false;
                    new_terror->timer.value = 0.0f;
                    new_terror->body->setPosition(new_terror->pos,
                                                  phys::PropagateToLinkedMotions(true));
                    new_terror->body->setRadius(new_terror->radius);
                    new_terror->user_tag.mSource.setFlag(7, is_deep);
                    new_terror->user_tag.mSource.setRadius(new_terror->radius);
                    new_terror->body->addToWorld();
                }
            }
        }

        for (auto it = mTerrors.active_items.begin(); it != mTerrors.active_items.end(); ++it) {
            if (it->body->isAddedToWorld())
                awareness->addLink2(it->body, 4, 0x20000);
        }
        for (auto it = mTerrors.active_items.begin(); it != mTerrors.active_items.end(); ++it)
            it->body->isAddedToWorld();
    }

    {
        sead::ScopedLock<sead::CriticalSection> lock(&mGrassCS);

        for (auto it = mGrassFires.active_items.begin(), end = mGrassFires.active_items.end();
             it != end; ++it) {
            Timer::update(&it->timer.value, rate);
            if (it->timer.value > 300.0f) {
                it->grasses->deactivate();
                auto* placement_mgr = map::PlacementMgr::instance();
                if (placement_mgr && !placement_mgr->isFlag2On()) {
                    sData.fire_pos = it->grass_pos;
                    sead::Delegate1R<ChemicalMgr, const act::ClusteredObject*, bool> callback(
                        this, &ChemicalMgr::onGrassBurnt);
                    placement_mgr->setClusteredObjectsVisible(it->grass_pos, 0.01f, false,
                                                              &callback);
                }
                mGrassFires.free(&*it);
                break;
            }
        }

        if (element->getType() == chm::ElementType::Fire &&
            !sead::DynamicCast<ElementChemiFirePlant>(element->getElement())) {
            auto* placement_mgr = map::PlacementMgr::instance();
            if (placement_mgr && !placement_mgr->isFlag2On()) {
                sead::Delegate1R<ChemicalMgr, const act::ClusteredObject*, bool> callback(
                    this, &ChemicalMgr::burnGrass);
                sData.fire_radius = radius;
                sData.fire_pos = pos;
                placement_mgr->forEachClusteredObject(pos, radius + 3.0f, &callback);
            }
        }
    }

    ++mElementIdx;
    ++mUpdraftIdx;
    ++mTerrorIdx;
}

static bool isInWater(const sead::Vector3f& pos) {
    phys::SphereCast cast(phys::ContactLayer(2), phys::GroundHit::HitAll, nullptr, 1,
                          phys::ShapeCast::Mode::_0, pos, 0.01f, "BurnDecorationGrasses",
                          phys::LowPriority::No);
    cast.enableLayer(phys::ContactLayer(6));
    return static_cast<phys::ShapeCast&>(cast).executeQuery();
}

// NON_MATCHING: the return paths are merged differently
bool ChemicalMgr::burnGrass(const act::ClusteredObject* object) {
    if (!act::InfoData::instance()->hasTag(object->name.cstr(), 0xe91ea5f6) || !object->visible)
        return true;

    const sead::Vector3f min = object->aabb.getMin() * object->scale + object->pos;
    const sead::Vector3f max = object->aabb.getMax() * object->scale + object->pos;
    const sead::Vector3f center = (min + max) * 0.5f;
    const f32 object_radius =
        sead::Mathf::min((max.x - min.x) * 0.5f, (max.z - min.z) * 0.5f) * 0.8f;
    const f32 half_height = (max.y - min.y) * 0.5f;
    const f32 radius = sead::Mathf::min(half_height, object_radius);

    const sead::Vector2f diff{center.x - sData.fire_pos.x, center.z - sData.fire_pos.z};
    if (diff.length() > sData.fire_radius + object_radius)
        return true;

    const f32 bottom = center.y - half_height;
    const f32 top = sead::Mathf::clamp(center.y + half_height, bottom + 1.3f, bottom + 1.6f);
    if (mDebugFlags.isOnBit(21))
        mWorld->getNumElements();
    if (top < sData.fire_pos.y - sData.fire_radius || bottom > sData.fire_pos.y + sData.fire_radius)
        return true;

    for (auto& fire : mGrassFires.active_items) {
        if (fire.grass_pos == object->pos)
            return true;
    }

    if (isInWater(object->pos))
        return true;
    if (mDebugFlags.isOnBit(10))
        return true;

    auto* fire = mGrassFires.alloc();
    if (!fire)
        return false;
    if (!fire->grasses->activate(object->pos, radius)) {
        fire->grasses->deactivate();
        mGrassFires.free(fire);
        return false;
    }
    fire->grass_pos = object->pos;
    fire->pos = object->pos;
    fire->radius = radius;
    fire->timer.value = 0.0f;
    return true;
}

chm::ObjectSet* ChemicalMgr::getObjects(phys::UserTag* tag) {
    if (auto* physics_tag = sead::DynamicCast<act::PhysicsUserTag>(tag)) {
        if (auto* actor = physics_tag->getActor(nullptr, nullptr)) {
            if (auto* objects = actor->getChemical())
                return objects;
        }
    } else if (auto* chemical_tag = sead::DynamicCast<ChemicalUserTag>(tag)) {
        return chemical_tag->getObjects();
    }
    return nullptr;
}

}  // namespace ksys::world
