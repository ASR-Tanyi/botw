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

class BoxParam;
class BoxRigidBody;
class CapsuleParam;
class CapsuleRigidBody;
class CharacterController;
class CharacterFormSet;
class ClothResource;
class ClothSet;
class CollisionInfo;
class ContactPointInfo;
class CylinderWaterRigidBody;
class NavMeshCharacter;
struct ParamSet;
class ModelBoneAccessor;
class RagdollController;
class RagdollInstance;
class RigidBodyFromShape;
class SphereParam;
class SphereRigidBody;
class RigidBodyResource;
class RigidBodySet;
struct RigidBodySetParam;
class SupportBoneWork;
class SystemGroupHandler;

class NavMeshCutMaybe {
public:
    enum class Type {
        _0 = 0,
        _1 = 1,
        _2 = 2,
        _3 = 3,
    };

    NavMeshCutMaybe();
    virtual ~NavMeshCutMaybe();

    // 0x0000007100f7ef9c
    bool init(hkpRigidBody* body, Type type, bool a3, NavMeshSubMaterial sub_material, u16 id,
              const sead::SafeString& name);

    // 0x0000007100f7f92c
    static u16 generateId();

    // 0x0000007100f7fac8
    void sub_7100F7FAC8(bool x);

    // 0x0000007100f7f430
    void sub_7100F7F430(hkpRigidBody* body);

    u32 getIdMaybe() const { return mIdMaybe; }
    bool isActiveMaybe() const { return _98 != nullptr; }

private:
    // TODO: incomplete
    u8 _8[0x98 - 0x8];
    /* 0x98 */ void* _98;
    u8 _a0[0xac - 0xa0];
    /* 0xac */ u32 mIdMaybe;
};
KSYS_CHECK_SIZE_NX150(NavMeshCutMaybe, 0xb0);

class UserTag;

/// Replaces the setup files that are specified in the physics parameters of an actor.
class SetupFileOverride {
public:
    virtual const sead::SafeString& getClothSetupFilePath() const = 0;
    virtual const sead::SafeString& getSupportBoneSetupFilePath() const = 0;
};

class InstanceSet : public sead::hostio::Node {
public:
    enum class Flag : u32 {
        _1 = 1 << 0,
        _2 = 1 << 1,
        DisableDraw = 1 << 2,
        _8 = 1 << 3,
        _10 = 1 << 4,
        OwnsModelBoneAccessor = 1 << 6,
        /// MapConstPassive or MapConstActive.
        MapConst = 1 << 7,
        MapConstPassive = 1 << 8,
        MapConstActive = 1 << 9,
        ViewerConstPassive = 1 << 10,
        _800 = 1 << 11,
        _8000 = 1 << 15,
        _10000 = 1 << 16,
        _20000 = 1 << 17,
        Fixed = 1 << 18,
        _200000 = 1 << 21,
        Cloth1 = 1 << 22,
        Cloth2 = 1 << 23,
        Cloth3 = 1 << 24,
        InDemo = 1 << 25,
        _40000000 = 1 << 30,
        _80000000 = 1u << 31,
    };

    InstanceSet(const sead::SafeString& actor_name, const sead::SafeString& actor_profile,
                ParamSet& param_set);
    virtual ~InstanceSet();

    void finalize();
    /// @param setup_files Optional
    bool init(UserTag* user_tag, res::RagdollBlendWeight* ragdoll_blend_weight,
              res::RagdollConfigList* ragdoll_config_list, sead::Heap* heap,
              res::Handle* pack_handle, const SetupFileOverride* setup_files, bool a7);

    const sead::SafeString& getName() const { return mName; }
    const ParamSet* getParamSet() const { return mParamSet; }
    SystemGroupHandler* getGroupHandler(ContactLayerType type) const { return _188[int(type)]; }
    SystemGroupHandler* getOwnGroupHandler(ContactLayerType type) const { return _178[int(type)]; }
    CharacterController* getCharacterController() const { return mCharacterController; }
    ClothSet* getClothSet() const { return mClothSet; }
    NavMeshCharacter* getNavMeshCharacter() const { return mNavMeshCharacter; }

    void setFlag2();
    void clothVisibleStuff();
    void setFixedAndPreserveImpulse(Fixed fixed, MarkLinearVelAsDirty mark_linear_vel_as_dirty);
    // 0x0000007100fbbec4
    void sub_7100FBBEC4(const sead::Matrix34f& mtx, f32 scale);
    bool sub_7100FBDE90(RigidBody* body) const;
    bool setModel(gsys::Model* model, sead::Heap* heap, f32 scale);
    void setInDemo();
    void resetInDemo();
    void clothVisibleStuff_0(s32 setting);
    void sub_7100FB9BAC(InstanceSet* other);
    u32 sub_7100FB9C2C() const;
    void resetFrozenState();
    void setUseSystemTimeFactor(bool use);
    void setEntityMotionFlag200(bool set);
    void clearFlag400000(bool clear);
    void setFixed(Fixed fixed);
    void updateMotionTypeRelatedFlags();
    void triggerScheduledMotionTypeChange();
    void sub_7100FBA508();
    void addToWorld();
    void removeFromWorld();
    /// Returns true if the system has finished removing all bodies from the world.
    bool removeFromWorldAndResetLinks();
    bool isRemovedFromWorld() const;
    void enableContactLayer(ContactLayer layer);
    void disableContactLayer(ContactLayer layer);
    void setContactNone();
    void resetMotionTypes();
    /// Returns -1 if there is no such character form.
    s32 findCharacterFormIndexMaybe(const sead::SafeString& name) const;
    void* sub_7100FBAEDC(s32 rigidbody_idx, s32 ragdoll_idx) const;
    void sub_7100FBB00C(RigidBody* body, RigidBodyParam* param);
    /// Resets the contact layers of all bodies in the rigid body sets.
    void resetBodySetsFromParam();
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
    bool hasActiveNavMeshCutMaybe() const;
    void sub_7100FC0288(RigidBody* body);
    /// Resets the contact layer and the ground hit of a body.
    bool resetBodyFromParam(RigidBody* body);
    bool resetBodySetFromParam(RigidBodySet* bodies);
    RigidBody* findRigidBody(const sead::SafeString& set_name, const sead::SafeString& name);
    RigidBody* findRigidBody(const sead::SafeString& set_name, const sead::SafeString& name) const;
    RigidBody* findRigidBody(const sead::SafeString& name) const;
    s32 findContactPointInfo(const sead::SafeString& name) const;
    s32 findCollisionInfo(const sead::SafeString& name) const;
    void sub_7100FBD284(const sead::Matrix34f& mtx);
    void sub_7100FBC890(const sead::Matrix34f& mtx, bool a2, bool a3);
    s32 sub_7100FBDA2C(const sead::SafeString& name) const;
    void changeRagdollControllerMaybe(s32 a1);
    void sub_7100FBD324(bool on, bool a2);
    bool sub_7100FBD390() const;
    void sub_7100FBD3EC(bool on);
    void sub_7100FBD410(const sead::Vector3f& value);
    void requestSuspendGravity(u8 type);
    void sub_7100FBD918(RigidBody* body, s32 value);
    void sub_7100FBD94C(RigidBody* body, bool a2);
    void sub_7100FBD984(bool a1);
    void setModelTranslate(const sead::Vector3f& translate);
    void resetRagdollControllerMaybe();
    bool setRagdollFactor(s32 idx, f32 factor);
    bool setRagdollBoneWeight(s32 idx, s32 bone_idx, f32 weight);
    bool setRagdollBoneWeight(s32 idx, const sead::SafeString& rigid_name, f32 weight);
    void setRagdollFrictionScale(f32 scale);
    void sub_7100FBDD40(bool on);
    s32 get112() const { return _112; }
    void setGroupHandler(SystemGroupHandler* handler);
    SphereRigidBody* createSphereRigidBody(SphereParam* param, sead::Heap* heap);
    CapsuleRigidBody* createCapsuleRigidBody(CapsuleParam* param, sead::Heap* heap);
    BoxRigidBody* createBoxRigidBody(BoxParam* param, sead::Heap* heap);
    CylinderWaterRigidBody* createCylinderWaterRigidBody(RigidBodyInstanceParam* param,
                                                         sead::Heap* heap);
    RigidBody* cloneRigidBody(const RigidBodyFromShape* body, sead::Heap* heap);
    void deleteRigidBody(RigidBody* body);
    bool containsRigidBody(RigidBody* body) const;
    bool sub_7100FBE184(RigidBody* body) const;
    void linkGroupHandlerMaybe(SystemGroupHandler* handler, ContactLayerType type);
    // 0x0000007100fbdf08
    bool hasLinkMatrix(RigidBody* body) const;
    /// Returns an invalid key if there is no link matrix for the body.
    gsys::BoneAccessKey getLinkBoneKey(RigidBody* body) const;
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
    class ParamAccessor;

    void finalizeRigidBodies();
    void finalizeGroupHandlers();
    void finalizeContactInfo();
    void finalizeCharacterController();
    void finalizeRagdoll();
    void finalizeModelBoneAccessor();
    void finalizeCloth();
    void finalizeClothSet();
    void finalizeSupportBone();
    void finalizeNavMeshCuts();

    bool initContactInfo(sead::Heap* heap);
    void initRigidBodies(sead::Heap* heap, res::Handle* pack_handle);
    RigidBodySet* createRigidBodySetFromShape(const RigidBodySetParam* param, sead::Heap* heap);
    RigidBodySet* createRigidBodySetFromResource(const RigidBodySetParam* param,
                                                 RigidBodyResource* resource, sead::Heap* heap);
    bool initCharacterController(sead::Heap* heap, bool a2);
    void initRagdoll(sead::Heap* heap, res::Handle* pack_handle);
    bool doInitRagdoll(sead::Heap* heap, res::Handle* pack_handle);
    bool initCloth(sead::Heap* heap, const SetupFileOverride* setup_files,
                   res::Handle* pack_handle);
    bool initSupportBone(sead::Heap* heap, const SetupFileOverride* setup_files,
                         res::Handle* pack_handle);
    void initNavMeshCuts(sead::Heap* heap);
    bool doInitNavMeshCuts(sead::Heap* heap);

    void initLinkMatrices(sead::Heap* heap);
    bool setRagdollModel(sead::Heap* heap);
    void setSupportBoneModel(sead::Heap* heap);

    /// Returns null if there is no such set or body.
    RigidBody* getRigidBody(s32 set_idx, s32 idx) const;

    struct LinkMatrix {
        explicit LinkMatrix(RigidBody* body_) : body(body_) {}

        gsys::BoneAccessKeyEx key;
        /* 0x38 */ RigidBody* body;
        /* 0x40 */ s32 _40 = 0;
        /* 0x44 */ bool _44 = false;
        /* 0x45 */ bool _45 = false;
    };
    KSYS_CHECK_SIZE_NX150(LinkMatrix, 0x48);

    /// The link matrices of a model unit.
    struct ModelUnitLinks {
        sead::PtrArray<LinkMatrix> links;
        s32 model_unit_index = -1;
        InstanceSet* instance_set = nullptr;
    };
    KSYS_CHECK_SIZE_NX150(ModelUnitLinks, 0x20);

    sead::SafeString mName;
    ParamSet* mParamSet;
    sead::TypedBitFlag<Flag> mFlags;
    sead::BitFlag32 _24;
    gsys::Model* mModel{};
    f32 mScale = 1.0;
    UserTag* mUserTag{};
    sead::PtrArray<RigidBodySet> mRigidBodySets;
    sead::PtrArray<CollisionInfo> mCollisionInfo;
    sead::PtrArray<ContactPointInfo> mContactPointInfo;
    sead::Buffer<res::Handle*> mRigidBodySetResHandles;

    CharacterController* mCharacterController{};
    CharacterFormSet* mCharacterFormSet{};

    RagdollInstance* mRagdollInstance{};
    sead::Buffer<RagdollController*> mRagdollControllers;
    ContactPointInfo* mRagdollContactPointInfo{};
    res::Handle* mRagdollResHandle{};
    res::RagdollBlendWeight* mRagdollBlendWt{};
    res::RagdollConfigList* mRagdollConfigList{};

    res::Handle* mClothResHandle{};
    ClothResource* mClothRes{};
    ClothSet* mClothSet{};

    res::Handle* mSupportBoneResHandle{};
    SupportBoneWork* mSupportBone{};
    ModelBoneAccessor* mModelBoneAccessor{};

    NavMeshCharacter* mNavMeshCharacter{};
    sead::Buffer<NavMeshCutMaybe> mNavMeshCuts;
    u16 mNavMeshCutId{};
    /* 0x112 */ s8 _112 = -1;
    sead::ObjArray<LinkMatrix> mLinkMatricesMaybe;
    sead::Buffer<ModelUnitLinks> mModelUnitLinks;
    sead::TList<RigidBody*> mList;
    sead::TList<void*> _160;
    sead::SafeArray<SystemGroupHandler*, 2> _178;
    sead::SafeArray<SystemGroupHandler*, 2> _188;
};
KSYS_CHECK_SIZE_NX150(InstanceSet, 0x198);

}  // namespace ksys::phys
