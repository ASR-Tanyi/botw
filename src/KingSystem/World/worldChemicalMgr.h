#pragma once

#include <container/seadBuffer.h>
#include <container/seadObjList.h>
#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadScopedLock.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Chemical/chmWorld.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldChemicalElement.h"
#include "KingSystem/World/worldChemicalFarObj.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::act {
class Actor;
class Chemical;
struct ClusteredObject;
}  // namespace ksys::act

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
class SphereRigidBody;
class SystemGroupHandler;
}  // namespace ksys::phys

namespace ksys::world {

// TODO: incomplete
class ChemicalMgr : public Job, public chm::IElementFactory {
    SEAD_RTTI_OVERRIDE(ChemicalMgr, Job)
public:
    ChemicalMgr();
    ~ChemicalMgr() override;

    JobType getType() const override { return JobType::Chemical; }

    /// Moves the actor that is linked to the manager.
    void m3(const sead::Vector3f& pos) override;
    void m4(const sead::Vector3f& pos, f32 a) override;
    chm::ElementBase* create(const chm::ElementCreateArg& arg) override;

    void initBeforeStageGen();
    // 0x00000071010cb5c0
    void sub_71010CB5C0();
    void unload2();

    /// Removes burning grass.
    void removeGrassFire(const sead::Vector3f& pos);
    /// @param[out] is_near_lightning
    /// @param actor  Optional
    /// @return whether there is something that prevents the object from being created.
    // 0x00000071010cb9b4
    bool sub_71010CB9B4(bool* is_near_lightning, const map::Object* obj, act::Actor* actor,
                        bool use_lock);
    /// Checks whether there is a conductor near a position.
    bool isNearConductor(const map::Object* obj, const sead::Vector3f& pos) const;

    void onActorCreated(act::Actor* actor);
    void onActorDeleted(act::Actor* actor);

    /// Lets two objects affect each other during the next update.
    void sub_71010CBDCC(const act::Chemical* object, const act::Chemical* other, u8 type);
    void removeObject(const act::Chemical* object);

    bool sub_71010CC24C() const;
    EffectWind* allocEffectWind();
    bool freeEffectWind(EffectWind* wind);

    /// Randomly changes the speed of the wind that is felt by an object.
    /// @param direction  Unused.
    void updateWindSpeed(const sead::Vector3f& direction, f32* speed,
                         const chm::ElementInstance* element, const act::Chemical* object) const;

    void calc();
    void calcFarObjs();
    void calcElectricPairs();

    chm::World* getWorld() const { return mWorld; }
    phys::SystemGroupHandler* getGroupHandler() const { return mGroupHandler; }
    phys::ContactPointInfo* getObjectContactPoints() const { return mObjectContactPoints; }
    phys::ContactPointInfo* getElementContactPoints() const { return mElementContactPoints; }
    phys::ContactPointInfo* getWaterContactPoints() const { return mWaterContactPoints; }
    phys::CollisionInfo* getElementCollisions() const { return mElementCollisions; }

protected:
    void init_(sead::Heap* heap) override;

private:
    class ObjectPair {
    public:
        void set(act::Chemical* a, act::Chemical* b, u8 type) {
            mType = type;
            mA = a;
            mB = b;
        }

        act::Chemical* getA() const { return mA; }
        act::Chemical* getB() const { return mB; }
        u8 getType() const { return mType; }

    private:
        act::Chemical* mA;
        act::Chemical* mB;
        u8 mType;
    };

    template <typename T>
    struct Pool {
        void allocBuffer(s32 num, sead::Heap* heap);
        void freeBuffer();
        T* alloc();
        void free(T* item);
        void freeAll();

        sead::CriticalSection cs;
        sead::Buffer<T> buffer;
        sead::PtrArray<T> free_items;
        sead::PtrArray<T> active_items;
    };

    struct FrameTimer {
        ~FrameTimer() {}

        f32 value = 0.0f;
    };

    struct Updraft {
        UpdraftCylinder* cylinder;
        sead::Vector3f pos;
        f32 radius;
    };

    /// Lets actors know about fires.
    struct Terror {
        phys::SphereRigidBody* body;
        act::AwarenessSourceUserTag user_tag{nullptr};
        sead::Vector3f pos;
        f32 radius;
        FrameTimer timer;
        bool _8c;
    };

    struct GrassFire {
        BurnDecorationGrasses* grasses;
        sead::Vector3f pos;
        sead::Vector3f grass_pos;
        f32 radius;
        FrameTimer timer;
    };

    static chm::ObjectSet* getObjects(phys::UserTag* tag);

    void reset();

    void calcObjectContacts();
    void calcPairs(f32 count);
    void calcElementContacts(f32 count);
    void calcWaterContacts(f32 count);
    void calcElectricPairs(f32 count);
    void calcGrass();
    /// Creates updrafts, terrors and burning grass around fires. This only processes one element.
    void calcFires();

    /// @return whether the element is a fire that can cause updrafts.
    static bool isLargeFire(const chm::ElementInstance* element);
    /// Called for each grass object when its fire has burnt out.
    /// @return whether the object should be hidden.
    bool onGrassBurnt(const act::ClusteredObject* object);
    /// Burns a grass object if it is close to the fire that is being processed.
    /// @return whether to continue with the next object.
    bool burnGrass(const act::ClusteredObject* object);

    /* 0x028 */ sead::CriticalSection mCS;
    /* 0x068 */ sead::CriticalSection mGrassCS;
    /* 0x0a8 */ phys::SystemGroupHandler* mGroupHandler = nullptr;
    /* 0x0b0 */ phys::SystemGroupHandler* mEntityGroupHandler = nullptr;
    /* 0x0b8 */ sead::FixedObjList<ObjectPair, 64> mPairs;
    /* 0xae8 */ chm::World* mWorld = nullptr;
    /* 0xaf0 */ phys::ContactPointInfo* mObjectContactPoints = nullptr;
    /* 0xaf8 */ phys::ContactPointInfo* mElementContactPoints = nullptr;
    /* 0xb00 */ phys::ContactPointInfo* mWaterContactPoints = nullptr;
    /* 0xb08 */ phys::CollisionInfo* mElementCollisions = nullptr;
    /* 0xb10 */ u8 _b10 = 0;
    /* 0xb14 */ sead::BitFlag32 mDebugFlags = 0xd;
    /* 0xb18 */ s32 mElementIdx = 0;
    /* 0xb20 */ Pool<Updraft> mUpdrafts;
    /* 0xb90 */ s32 mUpdraftIdx = 0;
    /* 0xb98 */ Pool<Terror> mTerrors;
    /* 0xc08 */ s32 mTerrorIdx = 0;
    /* 0xc10 */ Pool<EffectWind> mWinds;
    /* 0xc80 */ Pool<GrassFire> mGrassFires;
    /* 0xcf0 */ f32 mTime = 0.0f;
    /* 0xcf8 */ ChemicalFarObjMgr mFarObjMgr;
    /* 0xd88 */ act::BaseProcLink mActorLink;
    /* 0xd98 */ s32 mHotWaterSubMaterial = 0;
    /* 0xd9c */ u16 mNumPairs = 0;
    /* 0xd9e */ u16 mNumContacts = 0;
    /* 0xda0 */ u16 mNumElementContacts = 0;
    /* 0xda2 */ u16 mNumObjectContacts = 0;
    /* 0xda4 */ u16 mNumGrassElements = 0;
    /* 0xda6 */ u16 _da6 = 0;
    /* 0xda8 */ UpdraftCylinder* mUpdraft = nullptr;
    /* 0xdb0 */ Tornado* mTornado = nullptr;
    /* 0xdb8 */ u32 _db8 = 0;
};
KSYS_CHECK_SIZE_NX150(ChemicalMgr, 0xdc0);

}  // namespace ksys::world
