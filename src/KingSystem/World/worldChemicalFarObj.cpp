#include "KingSystem/World/worldChemicalFarObj.h"
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Utils/InitTimeInfo.h"
#include "KingSystem/World/worldActorWorldInfo.h"
#include "KingSystem/World/worldChemicalMgr.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

static util::InitConstants sInitConstants;

static volatile bool sResetRequested;
static volatile bool sShowDebugInfo;

static const sead::SafeString sShapeName = "(FarObj)";
static const sead::SafeArray<sead::SafeString, 3> sShapeResTypes = {{
    "wood_fuel_noburnout",
    "wood_bluefire",
    "cook_pot",
}};

using ShapeType = ChemicalFarObj::ShapeType;

static const ChemicalFarObj::Param sParams[] = {
    {ShapeType::WoodFuel, true, false, false, true, 0.2f, {0, 1.4f, 0}, "FidObj_TorchStand_A_01"},
    {ShapeType::WoodFuel,
     false,
     false,
     false,
     true,
     0.2f,
     {0, 1.4f, 0},
     "FidObj_TorchStandOff_A_01"},
    {ShapeType::WoodFuel, true, false, false, true, 0.2f, {0, 1.4f, 0}, "FidObj_TorchStandOn_A_01"},
    {ShapeType::WoodFuel,
     false,
     false,
     false,
     true,
     0.55f,
     {0, 2.9f, 0},
     "TwnObj_Village_FishingFireTorchOff_A_01"},
    {ShapeType::WoodFuel,
     false,
     false,
     false,
     true,
     0.7f,
     {0, 3.8f, 1.6f},
     "TwnObj_Village_FishingFireTorchOff_A_02"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.55f,
     {0, 2.9f, 0},
     "TwnObj_Village_Fishing_FireTorchOn_A_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.7f,
     {0, 3.8f, 1.6f},
     "TwnObj_Village_Fishing_FireTorchOn_A_02"},
    {ShapeType::WoodBlueFire,
     true,
     true,
     true,
     true,
     0.4f,
     {0, 1.7f, 0},
     "TwnObj_AncientCandlePole_A_01"},
    {ShapeType::WoodBlueFire,
     false,
     true,
     true,
     true,
     0.4f,
     {0, 1.7f, 0},
     "TwnObj_AncientCandlePoleOff_A_01"},
    {ShapeType::WoodBlueFire,
     true,
     true,
     true,
     true,
     0.4f,
     {0, 1.8f, 0},
     "TwnObj_AncientCandlePoleRoof_A_01"},
    {ShapeType::WoodBlueFire,
     false,
     true,
     true,
     true,
     0.4f,
     {0, 1.8f, 0},
     "TwnObj_AncientCandlePoleRoofOff_A_01"},
    {ShapeType::WoodBlueFire,
     true,
     true,
     true,
     true,
     0.4f,
     {0, 0.55f, 0},
     "TwnObj_AncientReactorCore_A_01"},
    {ShapeType::WoodBlueFire,
     false,
     true,
     true,
     true,
     0.4f,
     {0, 0.55f, 0},
     "TwnObj_AncientReactorCoreOff_A_01"},
    {ShapeType::WoodFuel, true, false, false, true, 0.2f, {0, 0, 0}, "Fire_For_MapObj_S"},
    {ShapeType::WoodFuel, true, false, false, true, 0.75f, {0, 0, 0}, "Fire_For_MapObj_L"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.35f,
     {0, 1.45f, 0.15f},
     "TwnObj_City_GerudoTorchStand_A_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.4f,
     {0, 0.9f, 0.2f},
     "TwnObj_HyruleCastleObject_WallTorchOn_A_01"},
    {ShapeType::WoodFuel,
     false,
     false,
     false,
     true,
     0.4f,
     {0, 0.9f, 0.2f},
     "TwnObj_HyruleCastleObject_WallTorch_A_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.3f,
     {0, 0.5f, 0.75f},
     "TwnObj_HyruleCastleObject_WallTorchOn_B_01"},
    {ShapeType::WoodFuel,
     false,
     false,
     false,
     true,
     0.3f,
     {0, 0.5f, 0.75f},
     "TwnObj_HyruleCastleObject_WallTorch_B_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.3f,
     {0, 1.82f, 0},
     "TwnObj_HyruleCastleObject_StandTorchOn_A_01"},
    {ShapeType::WoodFuel,
     false,
     false,
     false,
     true,
     0.3f,
     {0, 1.82f, 0},
     "TwnObj_HyruleCastleObject_StandTorch_A_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.6f,
     {0, 1.1f, 0},
     "TwnObj_HyruleCastleObject_BigTorchOn_B_01"},
    {ShapeType::WoodFuel,
     false,
     false,
     false,
     true,
     0.6f,
     {0, 1.1f, 0},
     "TwnObj_HyruleCastleObject_BigTorch_B_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.25f,
     {0, 0.9f, 0},
     "TwnObj_HyruleCastleObject_TableTorchOn_A_01"},
    {ShapeType::WoodFuel,
     false,
     false,
     false,
     true,
     0.25f,
     {0, 0.9f, 0},
     "TwnObj_HyruleCastleObject_TableTorch_A_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.2f,
     {0, 1.4f, 0},
     "FldObj_TorchStandBone_A_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.65f,
     {0, 5.8f, -0.1f},
     "FldObj_TorchStandRiverside_A_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.2f,
     {0, 1.5f, 0},
     "FidObj_SecretBase_TorchStand_A_01"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.2f,
     {0, 1.4f, 0},
     "FidObj_TorchStand_A_01_100enemy"},
    {ShapeType::WoodFuel,
     true,
     false,
     false,
     true,
     0.2f,
     {0, 1.4f, 0},
     "FldObj_TorchStandBone_A_01_100enemy"},
};

const sead::SafeString& ChemicalFarObj::Shape::getResTypeId() const {
    return sShapeResTypes.mBuffer[s32(type)];
}

const sead::SafeString& ChemicalFarObj::Shape::getName() const {
    return sShapeName;
}

const chm::IShape& ChemicalFarObj::Root::getShape(int idx) const {
    return shape;
}

ChemicalFarObj::~ChemicalFarObj() {
    if (mWorldInfo) {
        delete mWorldInfo;
        mWorldInfo = nullptr;
    }
    if (mBody) {
        delete mBody;
        mBody = nullptr;
    }
}

void ChemicalFarObj::init(sead::Heap* heap, ChemicalMgr* mgr) {
    phys::SphereParam param;
    param.name = "ChemicalFarObj";
    param.contact_layer = phys::ContactLayer::SensorChemical;
    param.radius = 0.5f;
    param.motion_type = phys::MotionType::Keyframed;
    param.mass = 15.0f;
    mBody = phys::SphereRigidBody::make(&param, heap);
    mBody->setUserTag(&mUserTag);

    mWorldInfo = new (heap) ActorWorldInfo;
    mObjects.initForRigidBody(&mRoot, mBody, mgr, heap);
    mObjects.setEnvInfo(&mWorldInfo->getEnvInfo());
    ++mStatus;
}

bool ChemicalFarObj::activate(const Param& param, map::Object* obj, const State* state) {
    void* user = nullptr;
    auto* placement_mgr = map::PlacementMgr::instance();
    if (placement_mgr && placement_mgr->mPlacementActors) {
        const auto& data = placement_mgr->mPlacementActors->mActorData[obj->getActorDataIdx()];
        user = data._f0 ? data._f0->_10 : nullptr;
    }

    mMapObject = obj;
    mIsInfinite = param.is_infinite;
    mUseRevivalFlag = param.use_revival_flag;

    if (mWorldInfo) {
        const f32 scale = obj->getScale().x;
        sead::Matrix34f mtx;
        mtx.makeR(obj->getRotate());
        sead::Vector3f pos = param.offset;
        pos *= scale;
        pos.rotate(mtx);
        const sead::Vector3f translate = obj->getTranslate();
        pos += translate;
        mWorldInfo->reset();
        mWorldInfo->setPos(pos, param.radius);
        mWorldInfo->setFlag10();
        mWorldInfo->setFlag20();
    }

    if (mBody) {
        const f32 scale = obj->getScale().x;
        sead::Matrix34f mtx;
        mtx.makeR(obj->getRotate());
        sead::Vector3f pos = param.offset;
        pos *= scale;
        pos.rotate(mtx);
        const sead::Vector3f translate = obj->getTranslate();
        pos += translate;
        if (auto* body = sead::DynamicCast<phys::SphereRigidBody>(mBody)) {
            body->setRadius(scale * param.radius);
            body->setPosition(pos, phys::PropagateToLinkedMotions{true});
            body->addToWorld();
        }
    }

    auto* body = mObjects.getBody(0);
    if (!body)
        return false;

    mRoot.shape.type = param.shape_type;
    mObjects.getObject(0)->init(&mRoot.shape, mObjects.getBody(0));
    mObjects.getObject(0)->setFlag20();
    mObjects.getObject(0)->setFlag40();
    body->resetLinkedRigidBodies();
    mObjects.setEnvInfo(&mWorldInfo->getEnvInfo());
    body->set10(user);
    body->setFlag800Off(param._7);
    mObjects.getObject(0)->addToWorld(Manager::instance()->getChemicalWorld());

    const bool* initial_state = &param.is_burning;
    if (state)
        initial_state = &state->is_burning;
    bool burning = *initial_state;
    if (param.use_revival_flag)
        burning = burning || obj->checkRevivalFlag(map::ActorData::Flag::RevivalForUsed);

    mIsBurning = false;
    if (burning) {
        mObjects.getObject(0)->ignite(param.is_infinite, 2, false, true, false);
        mIsBurning = true;
    }

    ++mStatus;
    return true;
}

void ChemicalFarObj::calc() {
    if (mWorldInfo)
        mWorldInfo->calc();

    if (mObjects.getObject(0)->getVolume() != mBody->getVolume())
        mObjects.getObject(0)->sub_7100D97578();

    if (mIsBurning) {
        if (mObjects.getObject(0)->getC0() != act::Chemical::Burn) {
            mIsBurning = false;
            if (mUseRevivalFlag)
                mMapObject->setRevivalFlagValueIf(map::ActorData::Flag::RevivalForUsed, false);
        }
    } else {
        const bool is_infinite = mIsInfinite;
        const auto* object = mObjects.getObject(0);
        if (is_infinite ? object->getC0() == act::Chemical::Burn && object->isInfiniteFire() :
                          object->getC0() == act::Chemical::Burn) {
            mIsBurning = true;
            if (mUseRevivalFlag)
                mMapObject->setRevivalFlagValueIf(map::ActorData::Flag::RevivalForUsed, true);
        }
    }
}

const ChemicalFarObj::Param* ChemicalFarObj::findParam(const sead::SafeString& actor_name) {
    for (s32 i = 0; i < s32(std::size(sParams)); ++i) {
        if (actor_name == sParams[i].actor_name)
            return &sParams[i];
    }
    return nullptr;
}

bool ChemicalFarObj::isFarObjActor(const sead::SafeString& actor_name) {
    for (s32 i = 0; i < s32(std::size(sParams)); ++i) {
        if (actor_name == sParams[i].actor_name)
            return true;
    }
    return false;
}

inline void ChemicalFarObj::requestRemove() {
    mObjects.getObject(0)->requestRemoveFromWorld();
    mBody->removeFromWorld();
    ++mStatus;
}

inline void ChemicalFarObj::removeImmediately() {
    if (mStatus != Status_Active && mStatus != Status_Removing)
        return;
    mObjects.getObject(0)->removeFromWorld();
    mBody->removeFromWorldImmediately();
    onRemoved();
}

inline void ChemicalFarObj::onRemoved() {
    mObjects.getObject(0)->sub_7100D8EEE0();
    mStatus = Status_Free;
}

inline bool ChemicalFarObj::isRemoved() {
    if (mObjects.getObject(0)->isFlag2Set() || mObjects.getObject(0)->isFlag10Set8())
        return false;
    return !mBody->isAddedToWorld();
}

void ChemicalFarObjMgr::Pool::allocBuffer(s32 num, sead::Heap* heap) {
    buffer.tryAllocBuffer(num, heap);
    free_objs.allocBuffer(num, heap);
    active_objs.allocBuffer(num, heap);
    removing_objs.allocBuffer(num, heap);
    for (s32 i = 0; i < num; ++i)
        free_objs.pushBack(&buffer[i]);
}

void ChemicalFarObjMgr::Pool::freeBuffer() {
    removing_objs.freeBuffer();
    active_objs.freeBuffer();
    free_objs.freeBuffer();
    buffer.freeBuffer();
}

inline ChemicalFarObj* ChemicalFarObjMgr::Pool::alloc() {
    sead::ScopedLock<sead::CriticalSection> lock(&cs);
    auto* obj = free_objs.popBack();
    if (obj)
        active_objs.pushBack(obj);
    return obj;
}

inline void ChemicalFarObjMgr::Pool::remove(ChemicalFarObj* obj) {
    sead::ScopedLock<sead::CriticalSection> lock(&cs);
    s32 idx = 0;
    for (auto& other : active_objs) {
        if (&other != obj) {
            ++idx;
            continue;
        }
        active_objs.erase(idx);
        removing_objs.pushBack(obj);
        break;
    }
}

inline void ChemicalFarObjMgr::Pool::free(ChemicalFarObj* obj) {
    sead::ScopedLock<sead::CriticalSection> lock(&cs);
    if (!obj)
        return;
    s32 idx = 0;
    for (auto& other : removing_objs) {
        if (&other != obj) {
            ++idx;
            continue;
        }
        removing_objs.erase(idx);
        free_objs.pushBack(obj);
        break;
    }
}

inline void ChemicalFarObjMgr::Pool::freeAll() {
    sead::ScopedLock<sead::CriticalSection> lock(&cs);
    for (auto& obj : removing_objs)
        free_objs.pushBack(&obj);
    removing_objs.clear();
    for (auto& obj : active_objs)
        free_objs.pushBack(&obj);
    active_objs.clear();
}

ChemicalFarObjMgr::ChemicalFarObjMgr() = default;

ChemicalFarObjMgr::~ChemicalFarObjMgr() = default;

void ChemicalFarObjMgr::init(sead::Heap* heap, ChemicalMgr* mgr) {
    mPool.allocBuffer(80, heap);
    for (auto& obj : mPool.buffer)
        obj.init(heap, mgr);
}

template <typename... Args>
static void drawDebugText(const char* format, Args... args) {
    // The actual draw call does not exist in release builds.
    sead::FormatFixedSafeString<256> text(format, args...);
}

// NON_MATCHING: the entry conditions of the loops are unsigned comparisons in the original
void ChemicalFarObjMgr::calc() {
    sead::ScopedLock<sead::CriticalSection> lock(&mPool.cs);

    auto* placement_mgr = map::PlacementMgr::instance();
    if (placement_mgr && placement_mgr->mPlacementActors) {
        auto* placement_actors = placement_mgr->mPlacementActors;
        auto& objs =
            placement_mgr->mTraverseResults[1 - placement_mgr->mTraverseResultIdx].pre_actors;
        auto* traverser = placement_actors->mTraverser;

        if (sResetRequested)
            sResetRequested = false;

        if (mNextMapObjectIdx >= u32(objs.size()))
            mNextMapObjectIdx = 0;

        const u32 start = mNextMapObjectIdx;
        for (auto **it = objs.data() + s32(start), **end = objs.dataEnd(); it != end; ++it) {
            auto* obj = *it;
            if (!traverser->mFilter->m17(obj))
                break;
            if (mNextMapObjectIdx - start >= 32)
                break;

            if (obj->getFlags0().isOn(map::Object::Flag0(1)) && !obj->shouldSkipSpawn()) {
                auto& data = placement_actors->mActorData[obj->getActorDataIdx()];
                if (data.mFlags.isOnBit(map::ActorData::Flag::MapPassive) &&
                    data.mFlags.isOnBit(map::ActorData::Flag::_4)) {
                    act::BaseProc* proc = nullptr;
                    if (obj->getFlags0().isOn(map::Object::Flag0(6)))
                        proc = obj->tryGetProc(false);
                    if (!proc || !proc->isCalc())
                        create(obj, data, nullptr);
                }
            }
            ++mNextMapObjectIdx;
        }

        if (mNextObjIdx >= u32(mPool.active_objs.size()))
            mNextObjIdx = 0;
        const u32 start_obj = mNextObjIdx;
        for (auto **it = mPool.active_objs.data() + s32(start_obj),
                  **end = mPool.active_objs.dataEnd();
             it != end; ++it) {
            if (mNextObjIdx - start_obj >= 8)
                break;
            auto* obj = *it;
            if (obj->getMapObject()->getId() != placement_mgr->mTraverseId) {
                remove(obj);
                break;
            }
            ++mNextObjIdx;
        }
    }

    for (auto it = mPool.removing_objs.begin(), end = mPool.removing_objs.end(); it != end; ++it) {
        if (it->isRemoved()) {
            it->onRemoved();
            mPool.free(&*it);
            break;
        }
    }

    for (auto& obj : mPool.active_objs)
        obj.calc();

    if (sShowDebugInfo) {
        drawDebugText("ChemicalFarObj");
        drawDebugText("Alloc: %2d / %2d", mPool.active_objs.size(), mPool.buffer.size());
    }
}

ChemicalFarObj* ChemicalFarObjMgr::create(map::Object* obj, const map::ActorData& data,
                                          const ChemicalFarObj::State* state) {
    const auto* param = ChemicalFarObj::findParam(data.mActorName);
    if (!param)
        return nullptr;

    for (auto& far_obj : mPool.active_objs) {
        if (far_obj.getMapObject() == obj)
            return nullptr;
    }
    for (auto& far_obj : mPool.removing_objs) {
        if (far_obj.getMapObject() == obj)
            return nullptr;
    }

    auto* far_obj = mPool.alloc();
    if (far_obj) {
        if (far_obj->activate(*param, obj, state))
            return far_obj;
        mPool.remove(far_obj);
    }
    mPool.free(far_obj);
    return nullptr;
}

void ChemicalFarObjMgr::remove(ChemicalFarObj* obj) {
    obj->requestRemove();
    mPool.remove(obj);
}

void ChemicalFarObjMgr::releaseAll() {
    sead::ScopedLock<sead::CriticalSection> lock(&mPool.cs);
    for (auto& obj : mPool.active_objs)
        obj.removeImmediately();
    for (auto& obj : mPool.removing_objs)
        obj.removeImmediately();
    mPool.freeAll();
}

void ChemicalFarObjMgr::releaseAll2() {
    releaseAll();
}

void ChemicalFarObjMgr::onActorCreated(act::Actor* actor) {
    sead::ScopedLock<sead::CriticalSection> lock(&mPool.cs);

    auto* map_obj = actor->getMapObject();
    if (!map_obj || !actor->getChemical())
        return;
    auto* body = actor->getChemical()->getBody(0);
    if (!body)
        return;

    for (auto it = mPool.active_objs.begin(), end = mPool.active_objs.end(); it != end; ++it) {
        if (map_obj != it->getMapObject())
            continue;
        auto* far_body = it->getObjects().getBody(0);
        if (!far_body)
            continue;

        actor->getChemical()->getObject(0)->copyState(*it->getObjects().getObject(0));
        actor->getWorldInfo()->getEnvInfo().copyFrom(it->getWorldInfo()->getEnvInfo());
        body->moveEffectsFrom(far_body);
        body->setFlag10000();
        remove(&*it);
        break;
    }
}

void ChemicalFarObjMgr::onActorDeleted(act::Actor* actor) {
    sead::ScopedLock<sead::CriticalSection> lock(&mPool.cs);

    auto* map_obj = actor->getMapObject();
    if (!map_obj)
        return;

    for (auto& obj : mPool.active_objs) {
        if (map_obj == obj.getMapObject())
            return;
    }

    auto* placement_mgr = map::PlacementMgr::instance();
    if (!placement_mgr || !placement_mgr->mPlacementActors)
        return;
    auto* placement_actors = placement_mgr->mPlacementActors;
    if (!actor->getChemical())
        return;
    auto* body = actor->getChemical()->getBody(0);
    if (!body)
        return;

    ChemicalFarObj::State state;
    state.is_burning = body->getObject()->getC0() == act::Chemical::Burn;
    auto* obj = create(map_obj, placement_actors->mActorData[map_obj->getActorDataIdx()], &state);
    if (!obj || !actor->getChemical())
        return;

    obj->getObjects().getObject(0)->copyState(*actor->getChemical()->getObject(0));
    obj->getWorldInfo()->getEnvInfo().copyFrom(actor->getWorldInfo()->getEnvInfo());
    if (auto* far_body = obj->getObjects().getBody(0))
        far_body->moveEffectsFrom(body);
}

}  // namespace ksys::world
