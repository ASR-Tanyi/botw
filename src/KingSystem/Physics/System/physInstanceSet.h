#pragma once

#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyParam.h"

namespace gsys {
class Model;
}

namespace sead {
class DirectResource;
}

namespace ksys::res {
class Handle;
class RagdollBlendWeight;
class RagdollConfigList;
}  // namespace ksys::res

namespace ksys::phys {

class CharacterController;
class CharacterFormSet;
class ClothSet;
class CollisionInfo;
class ContactPointInfo;
class NavMeshCharacter;
struct ParamSet;
class RagdollInstance;
class SphereParam;
class SphereRigidBody;
class RigidBodySet;
class SystemGroupHandler;

class NavMeshCutMaybe {
public:
    // 0x0000007100f7fac8
    void sub_7100F7FAC8(bool x);

    u32 getIdMaybe() const { return mIdMaybe; }

private:
    // TODO: incomplete
    u8 _0[0xac];
    /* 0xac */ u32 mIdMaybe;
};
KSYS_CHECK_SIZE_NX150(NavMeshCutMaybe, 0xb0);

class UserTag;

class InstanceSet : public sead::hostio::Node {
public:
    enum class Flag : u32 {
        _1 = 1 << 0,
        _2 = 1 << 1,
        DisableDraw = 1 << 2,
        _8 = 1 << 3,
        _10 = 1 << 4,
        _800 = 1 << 11,
        _20000 = 1 << 17,
        _200000 = 1 << 21,
        Cloth1 = 1 << 22,
        Cloth2 = 1 << 23,
        Cloth3 = 1 << 24,
        InDemo = 1 << 25,
        _80000000 = 1u << 31,
    };

    InstanceSet(const sead::SafeString& actor_name, const sead::SafeString& actor_profile,
                const ParamSet& param_set);
    virtual ~InstanceSet();

    const sead::SafeString& getName() const { return mName; }
    const ParamSet* getParamSet() const { return mParamSet; }
    SystemGroupHandler* getGroupHandler(ContactLayerType type) const { return _188[int(type)]; }
    SystemGroupHandler* getOwnGroupHandler(ContactLayerType type) const { return _178[int(type)]; }
    CharacterController* getCharacterController() const { return mCharacterController; }
    ClothSet* getClothSet() const { return mClothSet; }
    NavMeshCharacter* getNavMeshCharacter() const { return mNavMeshCharacter; }

    void setFlag2();
    // 0x0000007100fb9d24
    void resetFrozenState();
    // 0x0000007100fba0f4
    void updateMotionTypeRelatedFlags();
    // 0x0000007100fba174
    void triggerScheduledMotionTypeChange();
    void clothVisibleStuff();
    // 0x0000007100fb9c54
    void calcMaybe(bool a1, bool a2);
    // 0x0000007100fbbec4
    void sub_7100FBBEC4(const sead::Matrix34f& mtx, f32 scale);
    // 0x0000007100fbde90
    bool sub_7100FBDE90(RigidBody* body) const;
    bool setModel(gsys::Model* model, sead::Heap* heap, f32 scale);
    // 0x0000007100fb9f30
    void clearFlag400000(bool clear);
    void setInDemo();
    void resetInDemo();
    void clothVisibleStuff_0(s32 setting);
    void sub_7100FB9BAC(InstanceSet* other);
    u32 sub_7100FB9C2C() const;
    void sub_7100FBA9BC();
    void sub_7100FBACE0(ContactLayer layer);
    void sub_7100FBAD74();
    void sub_7100FBADDC();
    /// Returns -1 if there is no such character form.
    // 0x0000007100fbe7f0
    s32 findCharacterFormIndexMaybe(const sead::SafeString& name) const;
    void* sub_7100FBAEDC(s32 rigidbody_idx, s32 ragdoll_idx) const;
    void sub_7100FBB00C(RigidBody* body, RigidBodyParam* param);
    void setMtxAndScale(const sead::Matrix34f& mtx, bool a2, bool a3, f32 scale);
    void sub_7100FBB4B4();
    RagdollInstance* getRagdollInstance() const { return mRagdollInstance; }
    bool hasActiveBody() const;
    bool hasRagdollContactPointInfo() const;
    s32 getNumRigidBodySets() const { return mRigidBodySets.size(); }
    RigidBodySet* getRigidBodySet(s32 idx) { return mRigidBodySets[idx]; }
    RigidBodySet* findRigidBodySet(const sead::SafeString& name);
    s32 findRigidBodySetIdx(const sead::SafeString& name) const;
    RigidBodySet* findRigidBodySet(const sead::SafeString& name) const;
    /// @param mtx Optional
    // 0x0000007100fc012c
    void addNavMeshCutsMaybe(const sead::Matrix34f* mtx);
    void removeNavMeshCutsMaybe();
    /// Resets the contact layer and the ground hit of a body.
    bool resetBodyFromParam(RigidBody* body);
    bool resetBodySetFromParam(RigidBodySet* bodies);
    void* findX(const sead::SafeString& a1, const sead::SafeString& a2) const;
    RigidBody* findRigidBody(const sead::SafeString& name) const;
    s32 findContactPointInfo(const sead::SafeString& name) const;
    s32 findCollisionInfo(const sead::SafeString& name) const;
    void sub_7100FBD284(const sead::Matrix34f& mtx);
    void sub_7100FBC890(const sead::Matrix34f& mtx, bool a2, bool a3);
    s32 sub_7100FBDA2C(const sead::SafeString& name) const;
    // 0x0000007100fbc838
    void sub_7100FBC838(s32 a1);
    // 0x0000007100fbd94c
    void sub_7100FBD94C(RigidBody* body, bool a2);
    // 0x0000007100fbdb90
    void sub_7100FBDB90(s32 idx, f32 weight);
    // 0x0000007100fbdc70
    void sub_7100FBDC70(f32 scale);
    // 0x0000007100fbdd40
    void sub_7100FBDD40(bool on);
    s32 get112() const { return _112; }
    void setGroupHandler(SystemGroupHandler* handler);
    // 0x0000007100fb9db0
    void setUseSystemTimeFactor(bool use);
    // 0x0000007100fc0300
    SphereRigidBody* sub_7100FC0300(SphereParam* param, sead::Heap* heap);
    void sub_7100FC0600(RigidBody* body);
    // 0x0000007100fbb374
    bool sub_7100FBB374(RigidBody* body) const;
    // 0x0000007100fbe184
    bool sub_7100FBE184(RigidBody* body) const;
    // 0x0000007100fbe0a0
    void linkGroupHandlerMaybe(SystemGroupHandler* handler, ContactLayerType type);
    // 0x0000007100fbdf08
    bool sub_7100FBDF08(RigidBody* body) const;
    NavMeshCutMaybe* getNavMeshCut(s32 idx);
    const sead::Buffer<NavMeshCutMaybe>* getNavMeshCuts() const;
    s32 getNum100() const { return mNavMeshCuts.size(); }
    bool isFlagOn(Flag flag) const { return mFlags.isOn(flag); }
    void setFlag800() { mFlags.set(Flag::_800); }
    void setFlag100000(bool on) { _24.change(0x100000, on); }
    void setFlag20000(bool on) {
        if (on)
            mFlags.set(Flag::_20000);
        else
            mFlags.reset(Flag::_20000);
    }

private:
    struct Unk1 {
        u8 _0[0x48];
    };

    sead::SafeString mName;
    const ParamSet* mParamSet;
    sead::TypedBitFlag<Flag> mFlags;
    sead::BitFlag32 _24;
    gsys::Model* mModel;
    f32 mScale;
    UserTag* mUserTag;
    sead::PtrArray<RigidBodySet> mRigidBodySets;
    sead::PtrArray<CollisionInfo> mCollisionInfo;
    sead::PtrArray<ContactPointInfo> mContactPointInfo;
    sead::Buffer<res::Handle*> mRigidBodySetResHandles;

    CharacterController* mCharacterController{};
    CharacterFormSet* mCharacterFormSet{};

    RagdollInstance* mRagdollInstance{};
    sead::Buffer<void*> _98;
    ContactPointInfo* mRagdollContactPointInfo{};
    res::Handle* mRagdollResHandle{};
    res::RagdollBlendWeight* mRagdollBlendWt;
    res::RagdollConfigList* mRagdollConfigList;

    res::Handle* mClothResHandle{};
    sead::DirectResource* mClothRes{};
    ClothSet* mClothSet;

    res::Handle* mSupportBoneResHandle{};
    void* _e8{};
    void* _f0{};

    NavMeshCharacter* mNavMeshCharacter;
    sead::Buffer<NavMeshCutMaybe> mNavMeshCuts;
    u16 _110{};
    /* 0x112 */ s8 _112;
    sead::ObjArray<Unk1> mLinkMatricesMaybe;
    sead::Buffer<void*> _138;
    sead::TList<RigidBody*> mList;
    sead::ListNode _160;
    u32 _170{};
    sead::SafeArray<SystemGroupHandler*, 2> _178;
    sead::SafeArray<SystemGroupHandler*, 2> _188;
};
KSYS_CHECK_SIZE_NX150(InstanceSet, 0x198);

}  // namespace ksys::phys
