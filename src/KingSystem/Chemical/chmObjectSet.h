#pragma once

#include <container/seadBuffer.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Chemical/chmBody.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

struct EnvInfo;
class World;

/// The chemical objects of an actor.
class ObjectSet {
public:
    ObjectSet();
    virtual ~ObjectSet();

    /// @return whether every body has been finalized.
    bool finalize(bool immediately);
    void init(phys::InstanceSet* physics, const Root* root, act::Actor* actor, sead::Heap* heap);
    /// Creates objects that only have one rigid body and that do not belong to an actor.
    void initForRigidBody(const IRoot* root, phys::RigidBody* body, world::ChemicalMgr* mgr,
                          sead::Heap* heap);

    void addToWorld(World* world);
    void requestRemoveFromWorld();

    void allocExtraBodies(s32 num, sead::Heap* heap);
    void freeExtraBodies();
    void addExtraBody(s32 idx, phys::RigidBody* body, act::Actor* actor, World* world,
                      EnvInfo* env_info, sead::Heap* heap);

    void setUserTag(phys::UserTag* tag);
    void resetBurnTimes();
    void setEnvInfo(EnvInfo* env_info);

    s32 getNumObjects() const { return mBodies.size() + mNumExtraObjects; }
    s32 getNumExtraObjects() const { return mNumExtraObjects; }
    s32 get68() const { return _68; }

    Body* getBody(s32 idx);
    const Body* getBody(s32 idx) const;
    /// Does not lock the critical section.
    Body& getBodyUnsafe(s32 idx) {
        return idx < mBodies.size() ? mBodies[idx] : mExtraBodies[idx - mBodies.size()];
    }
    act::Chemical* getObject(s32 idx);
    const act::Chemical* getObject(s32 idx) const;
    act::Chemical* getExtraObject(s32 idx);
    const act::Chemical* getExtraObject(s32 idx) const;
    act::Chemical* findObject(const sead::SafeString& shape_name);
    /// @return -1 if there is no such object.
    s32 findObjectIdx(const sead::SafeString& shape_name) const;
    bool hasRigidBody(const phys::RigidBody* body, s32 idx) const;

    void sub_7100E38588(s32 x);
    void sub_7100E38724(f32 value);
    void sub_7100E3889C(bool on);
    void sub_7100E38A78(bool on);
    void sub_7100E38C54(act::Actor* actor, bool on);
    bool sub_7100E392FC();
    /// Checks the state of every object that has rigid attribute 4.
    // TODO: figure out what the attribute is.
    bool isBurntOutMaybe();
    void sub_7100E39614(bool on);
    void setFlag400(bool on);
    /// Fades all effects.
    void stopEffects();

private:
    /* 0x08 */ mutable sead::CriticalSection mCS;
    /* 0x48 */ sead::BitFlag8 _48;
    /* 0x50 */ const IRoot* mRoot = nullptr;
    /* 0x58 */ sead::Buffer<Body> mBodies;
    /* 0x68 */ s32 _68 = 0;
    /* 0x6c */ s32 _6c = 0;
    /* 0x70 */ sead::Buffer<Body> mExtraBodies;
    /* 0x80 */ u32 mNumExtraObjects = 0;
};
KSYS_CHECK_SIZE_NX150(ObjectSet, 0x88);

}  // namespace ksys::chm
