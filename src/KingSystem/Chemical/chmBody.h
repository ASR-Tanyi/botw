#pragma once

#include <container/seadBuffer.h>
#include <container/seadObjArray.h>
#include <math/seadBoundBox.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmObjectHolder.h"
#include "KingSystem/Chemical/chmRoot.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class RigidBody;
class RigidBodySet;
class SystemGroupHandler;
class UserTag;
}  // namespace ksys::phys

namespace ksys::world {
class ChemicalMgr;
}

namespace ksys::xlink {
struct ChemicalEffects;
}

namespace ksys::chm {

/// A chemical object that belongs to an actor.
class Body : public ObjectHolder {
    SEAD_RTTI_OVERRIDE(Body, ObjectHolder)
public:
    Body();
    ~Body() override;

    void getMtx(sead::Matrix34f* mtx, const act::Chemical* object) const override;
    const sead::Vector3f& getPosition() const override { return mPosition; }
    const sead::Vector3f& m4() const override { return mVelocity; }
    void m5() override;
    // 0x0000007100e3c0a8
    void onStateUpdated(act::Chemical* object) override;
    void onUpdated() override;
    void onRemovedFromWorld() override;
    void m9(s32 x) override;
    void m10() override {}
    const sead::SafeString& getName() const override;
    void m12(sead::BufferedSafeString* str) const override;
    bool m13() const override;
    bool m14() const override;
    bool m15() const override;
    bool isAddedToWorld() const override;
    bool m17() const override;
    bool m18() const override;
    bool m19() const override;
    bool m20() const override;
    f32 getMass() const override { return mMass; }
    f32 m22() const override { return _290; }
    f32 getRigidBodyMass() const override;
    f32 getVolume() const override { return mVolume; }
    void setMass(f32 mass) override;
    bool m26() const override;
    bool m27(const act::Chemical* other) const override;
    f32 m28(const sead::Vector3f& direction) const override;
    bool m29() const override;
    // 0x0000007100e3e948
    void onOffensiveChanged(bool changed) override;
    bool m31() override;
    void onFireRemoved() override;
    bool m33() override;
    bool m34() const override;

    /// @return whether every rigid body has been removed.
    bool finalize(bool immediately);
    void stopEffects();
    void init(s32 idx, const IRoot* root, phys::InstanceSet* physics, act::Actor* actor,
              sead::Heap* heap);
    /// @param mgr  Optional
    void initForRigidBody(s32 idx, const IRoot* root, phys::RigidBody* body, act::Actor* actor,
                          sead::Heap* heap, world::ChemicalMgr* mgr);
    void init(sead::Heap* heap);
    void updatePosition();
    void setUserTag(phys::UserTag* tag);
    act::Chemical* sub_7100E3B79C();
    void moveEffectsFrom(Body* other);
    void resetLinkedRigidBodies();

    act::Actor* getActor() const { return mActor; }
    phys::SystemGroupHandler* getGroupHandler() const;
    act::Chemical* getObject() { return &mObject; }
    const act::Chemical* getObject() const { return &mObject; }
    const IRoot* getRoot() const { return mRoot; }
    s32 getIdx() const { return mIdx; }
    bool isMainRigidBody(const phys::RigidBody* body) const {
        return mRigids.size() > 0 && mRigids(0).body == body;
    }
    bool hasRigidBody(const phys::RigidBody* body) const {
        for (s32 i = 0; i < mRigids.size(); ++i) {
            if (mRigids[i].body == body)
                return true;
        }
        return false;
    }
    bool isRigidAttribute4Set() const { return mRoot->isRigidAttribute4Set(mIdx); }
    bool isRigidAttribute6Or14Set() const { return mRoot->isRigidAttribute6Or14Set(mIdx); }
    bool isFlag4000Set() const { return mFlags.isOn(0x4000); }
    /// @return the main rigid body.
    phys::RigidBody* getRigidBody() const { return mRigids.getBufferPtr()->body; }
    void setFlag10000() { mFlags.set(0x10000); }
    void setFlag800Off(bool off) {
        mFlags = !off ? mFlags.getDirect() | 0x800 : mFlags.getDirect() & ~0x800;
    }
    void set10(void* p) { _10 = p; }
    void setFlag400(bool on) { mFlags.change(0x400, on); }

private:
    friend class Element;
    friend class ElementFollowBody;

    struct Rigid {
        phys::RigidBody* body;
        phys::RigidBody* original_body;
        phys::RigidBodySet* body_set;
        /// Whether the rigid body was created by this class.
        bool is_owned;
        bool has_link_matrix;
        f32 scale;
        /// Only used for capsules and spheres.
        f32 radius;
        sead::BoundBox3f aabb;
    };
    KSYS_CHECK_SIZE_NX150(Rigid, 0x40);
    static constexpr s32 cMaxNumRigids = 255;

    static void addRigid(sead::ObjArray<Rigid>& rigids, phys::RigidBody* body,
                         phys::RigidBodySet* body_set, phys::InstanceSet* physics,
                         act::Actor* actor, sead::Heap* heap, bool is_target);
    static void resetRigid(Rigid* rigid);
    void initCommon(s32 idx, const IRoot* root, act::Actor* actor);
    void copyRigids(const sead::ObjArray<Rigid>& rigids, s32 num, sead::Heap* heap);

    bool isEffectActive(s32 idx) const;

    void updateMass(bool x);
    void initEffectFlags(act::Chemical* object);
    // 0x0000007100e3b87c
    void sub_7100E3B87C();
    // 0x0000007100e3be78
    void sub_7100E3BE78();
    // 0x0000007100e3cbc4
    void updateEffects();
    // 0x0000007100e3d4e8
    void stopEffect(s32 idx, bool x);

    /* 0x008 */ act::Actor* mActor = nullptr;
    /* 0x010 */ void* _10 = nullptr;
    /* 0x018 */ const IRoot* mRoot = nullptr;
    /* 0x020 */ xlink::ChemicalEffects* mEffects = nullptr;
    /* 0x028 */ world::ChemicalMgr* mChemicalMgr = nullptr;
    /* 0x030 */ sead::BitFlag32 mFlags;
    /* 0x034 */ u8 _34 = 0;
    /* 0x035 */ u8 _35 = 10;
    /* 0x036 */ u8 _36 = 0;
    /* 0x037 */ u8 _37 = 0;
    /* 0x038 */ u8 _38 = 0;
    /* 0x03c */ sead::BitFlag32 _3c;
    /* 0x040 */ act::Chemical mObject;
    /* 0x278 */ sead::Buffer<Rigid> mRigids;
    /* 0x288 */ s32 mIdx = 0;
    /* 0x28c */ f32 mMass = 0.0f;
    /* 0x290 */ f32 _290 = 0.0f;
    /* 0x294 */ f32 mVolume = 0.0f;
    /* 0x298 */ sead::Vector3f mScale = sead::Vector3f::ones;
    /* 0x2a4 */ sead::Vector3f mPosition{0, 0, 0};
    /* 0x2b0 */ sead::Vector3f mVelocity{0, 0, 0};
    /* 0x2bc */ s32 _2bc = 0;
    /* 0x2c0 */ u32 _2c0 = 0;
    /* 0x2c4 */ sead::BitFlag32 mEffectFlags;
    /* 0x2c8 */ u32 _2c8 = 0;
    /* 0x2cc */ u32 _2cc = 0;
    /* 0x2d0 */ u32 _2d0 = 0;
    /* 0x2d4 */ u32 _2d4 = 0;
};
KSYS_CHECK_SIZE_NX150(Body, 0x2d8);

inline phys::SystemGroupHandler* Body::getGroupHandler() const {
    if (!mActor)
        return nullptr;
    return mActor->getPhysics()->getGroupHandler(phys::ContactLayerType::Entity);
}

}  // namespace ksys::chm
