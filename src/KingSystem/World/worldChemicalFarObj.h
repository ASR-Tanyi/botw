#pragma once

#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadScopedLock.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Chemical/chmRoot.h"
#include "KingSystem/Chemical/chmShape.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class RigidBody;
}

namespace ksys::world {

class ActorWorldInfo;
class ChemicalMgr;

/// Attached to rigid bodies that belong to a set of chemical objects.
class ChemicalUserTag : public phys::UserTag {
    SEAD_RTTI_OVERRIDE(ChemicalUserTag, phys::UserTag)
public:
    explicit ChemicalUserTag(chm::ObjectSet* objects) : mObjects(objects) {}

    chm::ObjectSet* getObjects() const { return mObjects; }

private:
    chm::ObjectSet* mObjects;
};

/// A torch (or a similar object) that is too far away for its actor to be loaded. This makes it
/// possible to show the fire without the actor.
class ChemicalFarObj {
public:
    enum class ShapeType {
        WoodFuel = 0,
        WoodBlueFire = 1,
        CookPot = 2,
    };

    enum Status {
        Status_NotInitialized = 0,
        Status_Free = 1,
        Status_Active = 2,
        Status_Removing = 3,
    };

    struct State {
        bool is_burning;
        // TODO: this seems to be unused.
        s32 _4;
    };

    struct Param {
        ShapeType shape_type;
        bool is_burning;
        bool is_infinite;
        /// Whether the state of the fire is saved.
        bool use_revival_flag;
        bool _7;
        f32 radius;
        sead::Vector3f offset;
        const char* actor_name;
    };

    ChemicalFarObj() = default;
    virtual ~ChemicalFarObj();

    void init(sead::Heap* heap, ChemicalMgr* mgr);
    /// @param state  Overrides the initial state (optional)
    bool activate(const Param& param, map::Object* obj, const State* state);
    void calc();
    void requestRemove();
    void removeImmediately();
    void onRemoved();
    bool isRemoved();

    map::Object* getMapObject() const { return mMapObject; }
    chm::ObjectSet& getObjects() { return mObjects; }
    ActorWorldInfo* getWorldInfo() const { return mWorldInfo; }

    static const Param* findParam(const sead::SafeString& actor_name);
    /// Checks whether an actor can be replaced with a ChemicalFarObj.
    static bool isFarObjActor(const sead::SafeString& actor_name);

private:
    class Shape : public chm::IShape {
    public:
        const sead::SafeString& getResTypeId() const override;
        const sead::SafeString& getName() const override;
        float getVolumeOccupancy() const override { return 1.0f; }
        float getElementOcclusion() const override { return 1.0f; }

        ShapeType type = ShapeType::WoodFuel;
    };

    class Root : public chm::IRoot {
    public:
        int getNumShapes() const override { return 1; }
        const chm::IShape& getShape(int idx) const override;
        bool isRigidAttribute0Set(int idx) const override { return false; }
        bool isRigidAttribute1Set(int idx) const override { return false; }
        const sead::SafeString& getRigidSetName(int idx) const override {
            return sead::SafeString::cEmptyString;
        }
        bool isRigidAttribute2Set(int idx) const override { return false; }
        const sead::SafeString& getRigidName(int idx) const override {
            return sead::SafeString::cEmptyString;
        }
        bool rigidHasBurnOutTime(int idx) const override { return false; }
        float getRigidBurnOutTime(int idx) const override { return 0.0f; }
        bool isRigidAttribute3Set(int idx) const override { return true; }
        bool isRigidAttribute15Set(int idx) const override { return false; }
        float getRigidVolume(int idx) const override { return 1.0f; }
        bool isRigidAttribute9Set(int idx) const override { return true; }
        bool isRigidAttribute10Set(int idx) const override { return false; }
        float getRigidMass(int idx) const override { return 1.0f; }
        bool isRigidAttribute6Or14Set(int idx) const override { return false; }
        bool isRigidAttribute5Set(int idx) const override { return false; }
        bool isRigidAttribute4Set(int idx) const override { return false; }
        bool isRigidAttribute11Set(int idx) const override { return false; }
        bool isRigidAttribute12Set(int idx) const override { return false; }
        bool isRigidAttribute13Set(int idx) const override { return false; }
        bool isRigidAttribute14Set(int idx) const override { return false; }
        bool isRigidAttribute16Set(int idx) const override { return false; }

        Shape shape;
    };

    /* 0x08 */ s32 mStatus = Status_NotInitialized;
    /* 0x10 */ chm::ObjectSet mObjects;
    /* 0x98 */ Root mRoot{};
    /* 0xb0 */ map::Object* mMapObject = nullptr;
    /* 0xb8 */ phys::RigidBody* mBody = nullptr;
    /* 0xc0 */ ChemicalUserTag mUserTag{&mObjects};
    /* 0xd0 */ ActorWorldInfo* mWorldInfo = nullptr;
    /* 0xd8 */ bool mIsInfinite = false;
    /* 0xd9 */ bool mUseRevivalFlag = false;
    /* 0xda */ bool mIsBurning = false;
};
KSYS_CHECK_SIZE_NX150(ChemicalFarObj, 0xe0);

class ChemicalFarObjMgr {
public:
    ChemicalFarObjMgr();
    virtual ~ChemicalFarObjMgr();

    void init(sead::Heap* heap, ChemicalMgr* mgr);
    void calc();
    void releaseAll();
    void releaseAll2();

    /// Called when the actor for an object has been created.
    void onActorCreated(act::Actor* actor);
    /// Called when the actor for an object is about to be deleted.
    void onActorDeleted(act::Actor* actor);

private:
    struct Pool {
        ~Pool() { freeBuffer(); }

        void allocBuffer(s32 num, sead::Heap* heap);
        void freeBuffer();
        ChemicalFarObj* alloc();
        void remove(ChemicalFarObj* obj);
        void free(ChemicalFarObj* obj);
        void freeAll();

        sead::CriticalSection cs;
        sead::Buffer<ChemicalFarObj> buffer;
        sead::PtrArray<ChemicalFarObj> free_objs;
        sead::PtrArray<ChemicalFarObj> active_objs;
        sead::PtrArray<ChemicalFarObj> removing_objs;
    };

    ChemicalFarObj* create(map::Object* obj, const map::ActorData& data,
                           const ChemicalFarObj::State* state);
    void remove(ChemicalFarObj* obj);

    /* 0x08 */ Pool mPool;
    /* 0x88 */ u32 mNextMapObjectIdx = 0;
    /* 0x8c */ u32 mNextObjIdx = 0;
};
KSYS_CHECK_SIZE_NX150(ChemicalFarObjMgr, 0x90);

}  // namespace ksys::world
