#pragma once

#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actActorEditorNode.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actPhysicsConstraints.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Map/mapMubinIter.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Resource/Actor/resResourceModelList.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/AtomicLongBitFlag.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"

namespace gsys {
class Model;
}  // namespace gsys

namespace uking {
class MagneComponent;
}

namespace uking::act {
struct DieInfo;
class Rideable;
class RideableProcLink;
class RideInfo;
}  // namespace uking::act

namespace ksys {

namespace as {
class ASList;
}  // namespace as

namespace chm {
class ObjectSet;
}  // namespace chm

namespace evt {
class EventFlowActorSlot;
}

namespace map {
class Object;
struct ObjectLink;
enum class MapLinkDefType;
}  // namespace map

namespace mii {
class HylianInfo;
class UMii;
}  // namespace mii

namespace reaction {
class ActorReactions;
}

namespace phys {
class StaticCompoundRigidBodyGroup;
class InstanceSet;
class NavMeshCharacter;
class RigidBody;
class RagdollInstance;
class RigidBodySet;
class CharacterController;
class IkControllerBase;
}  // namespace phys

namespace res {
class Handle;
}  // namespace res

namespace world {
class ActorWorldInfo;
}

namespace xlink {
class XLink;
}  // namespace xlink

namespace act {

namespace ai {
class RootAi;
}

class LifeRecoverInfo;
class Actor;
class ActorAtkBase;
class ActorBind;
class ActorBoneControl;
class BoneControl;
class BoneControlSpine;
class ActorContactCollectorBase;
class ActorCreator;
class ActorLinkConstDataAccess;
class ActorParam;
class ActorAttention;
class ActorWeapons;
class AwarenessInstance;
class AwarenessSourceHolder;
class BaseProcLink;
class BoneHandleBase;
class Chemical;
class HeldState;
class ImpulseBaseProcLink;
class IDamageManager;
class IDropData;
class PartsActorList;
class PlayerArmors;
class Schedule;

// FIXME: move this to a separate file and rename
class UMiiModelLink {
public:
    explicit UMiiModelLink(Actor* actor) : mActor(actor) {}

    virtual void m0() {}
    virtual void m1() {}
    virtual void m2() {}
    virtual void m3() {}

private:
    Actor* mActor = nullptr;
};
KSYS_CHECK_SIZE_NX150(UMiiModelLink, 0x10);

struct ActorUniqueName {
    sead::BufferedSafeString* unique_name;
    sead::FixedSafeString<16> change_attention_type;
};
KSYS_CHECK_SIZE_NX150(ActorUniqueName, 0x30);

class Actor : public BaseProc, public ActorMessageTransceiver::IHandler {
public:
    enum class StasisFlag {
        _1 = 1,
        _2 = 2,
        _4 = 4,
    };

    enum class ActorFlag {
        _13 = 0x13,
        _18 = 0x18,
        _1c = 0x1c,
        _25 = 0x25,
        _29 = 0x29,
        _2b = 0x2b,
        _2d = 0x2d,
        _2e = 0x2e,
        _39 = 0x39,
        _3a = 0x3a,
    };

    enum class ActorFlag2 : u32 {
        InstEvent = 0x8,
        _10 = 0x10,
        _20 = 0x20,
        _40 = 0x40,
        NoDistanceCheck = 0x80,
        _100 = 0x100,
        _200 = 0x200,
        _400 = 0x400,
        _2000 = 0x2000,
        _8000 = 0x8000,
        _10000 = 0x10000,
        _400000 = 0x400000,
        _1000000 = 0x1000000,
        _2000000 = 0x2000000,
        Alive = 0x4000000,
        _10000000 = 0x10000000,
        _20000000 = 0x20000000,
        _40000000 = 0x40000000,
        _80000000 = 0x80000000,
    };

    enum class DeleteType {
        _1 = 1,
        _2 = 2,
        _3 = 3,
        _4 = 4,
        _5 = 5,
    };

    /// Node of a singly linked list.
    struct Unk5 {
        void* data;
        Unk5* next;
    };

    struct Unk4 {
        // 0x0000007100ebbcb8
        void sub_7100EBBCB8(bool a1);
    };

    // FIXME: rename and move this to a separate file
    struct Unk3 {
        // 0x000000710125122c
        void sub_710125122C();

        void* _0;
        sead::BitFlag16 _8;
        u8 _a[0x10 - 0xa];
        sead::BitFlag32 _10;
        sead::BitFlag32 _14;
        s32 _18;
        s32 _1c;
        u8 _20[0x26 - 0x20];
        sead::BitFlag16 _26;
        u8 _28[0x40 - 0x28];
        /// Time that was skipped, in frames.
        f32 _40;
    };

    explicit Actor(const CreateArg& arg);
    ~Actor() override;

    SEAD_RTTI_OVERRIDE(Actor, BaseProc)

public:
    const sead::SafeString& getProfile() const;
    const char* getUniqueName() const;

    ai::RootAi* getRootAi() const { return mRootAi; }
    bool isVillager() const { return mVillagerListNode.isLinked(); }
    const sead::Matrix34f* get7d0() const { return _7d0; }
    void set7d0(const sead::Matrix34f* mtx) { _7d0 = mtx; }
    const ActorParam* getParam() const { return mActorParam; }
    world::ActorWorldInfo* getWorldInfo() const { return mWorldInfo; }
    map::Object* getMapObject() const { return mMapObject; }
    const map::MubinIter& getMapObjIter() const { return mMapObjIter; }
    as::ASList* getASList() const { return mASList; }
    mii::UMii* getUMii() const { return mUMii; }
    ActorAttention* getAttention() const { return mAttention; }
    ActorBoneControl* getBoneControl() const { return mBoneControl; }
    chm::ObjectSet* getChemical() const { return mChemical; }
    bool isFadeOutDeleting() const { return mFadeOutDeleteType != 0; }

    const sead::Matrix34f& getMtx() const { return mMtx; }
    const sead::Vector3f& getVelocity() const { return mVelocity; }
    const sead::Vector3f& getAngVelocity() const { return mAngVelocity; }
    const sead::Vector3f& getScale() const { return mScale; }
    void setScale(const sead::Vector3f& scale) { mScale = scale; }
    const sead::Vector3f& getPreviousPos() const;
    const sead::Vector3f& getPreviousPos2() const { return mPreviousPos2; }
    const sead::Vector3f& get448() const { return _448; }
    const sead::Vector3f& get454() const { return _454; }
    const sead::Vector3f& get460() const { return _460; }
    const sead::Vector3f& get478() const { return _478; }
    const sead::Vector3f& getPreviousPos3() const { return mPreviousPos3; }
    f32 get490() const { return _490; }
    const sead::Vector3f& get46c() const { return _46c; }
    phys::StaticCompoundRigidBodyGroup* const& getFieldBodyGroup() const { return mFieldBodyGroup; }
    Schedule* getSchedule() const { return mSchedule; }
    /// Gets the home matrix in world space. (This matters for actors that belong to a field body
    /// group.)
    void getHomeMtx(sead::Matrix34f* mtx) const;
    const sead::Matrix34f& getHomeMtxLocal() const { return mHomeMtx; }
    // 0x00000071011db30c
    bool sub_71011DB30C() const;
    void setModelDrawDisabled(bool disabled);
    void setWarpEffectValueMaybe(f32 value);
    f32 getWarpEffectValueMaybe() const { return _4f4; }
    void setModelOpacity(f32 opacity);
    void applyModelOpacity();
    gsys::Model* getModel() const { return mModel; }
    ActorBind* getModelBindInfo() const { return mModelBindInfo; }
    phys::RigidBody* getMainBody() const { return mMainBody; }
    phys::RigidBody* getTgtBody() const { return mTgtBody; }
    phys::InstanceSet* getPhysics() const { return mPhysics; }
    BaseProcLink& getCreateArgLink() { return mCreateArgBaseProcLink; }
    PhysicsUserTag& getPhysicsUserTag() { return mPhysicsUserTag; }
    AwarenessInstance* getAwareness() const { return mAwareness; }
    Unk3* get598() const { return _598; }
    const sead::BoundBox3f& getAabb() const { return mAabb; }
    f32 get4f8() const { return _4f8; }
    AwarenessSourceHolder* getAwarenessSourceHolder() const { return mAwarenessSourceHolder; }

    ActorMessageTransceiver& getMsgTransceiver() { return mMsgTransceiver; }
    const MesTransceiverId* getMesTransceiverId() const { return mMsgTransceiver.getId(); }
    void sendMessage(const MesTransceiverId& dest, const MessageType& type, void* user_data,
                     bool ack);
    bool sendMessage(IMessageBroker& broker, const MessageType& type, void* user_data, bool ack);
    bool sendMessageOnProcessingThread(const MesTransceiverId& dest, const MessageType& type,
                                       void* user_data, bool ack);

    f32 getDeleteDistance() const {
        return sead::Mathf::sqrt(sead::Mathf::clampMin(mDeleteDistanceSq, 0.0f));
    }

    void setDeleteDistance(f32 distance) { mDeleteDistanceSq = sead::Mathf::square(distance); }

    phys::CharacterController* getCharacterController();
    // 0x00000071011db2d0
    phys::RagdollInstance* getRagdollInstance();
    // 0x0000007100ee686c
    bool actorAIGetBool(const sead::SafeString& key, bool default_) const;
    // 0x0000007100ee6818
    s32 actorAIGetInt(const sead::SafeString& key, s32 default_) const;
    bool getBoolParam(const sead::SafeString& key, bool default_) const;
    phys::RigidBody* getPhysicsMainBody() const;
    phys::RigidBody* findPhysicsBody(const char* group_name, const char* body_name) const;
    phys::RigidBodySet* getRigidBody(const char* name) const;

    void clearFlag(ActorFlag flag);
    bool checkFlag(ActorFlag flag) const;
    void setFlag(ActorFlag flag);
    void setFlag(ActorFlag flag, bool on);
    bool deleteEx(DeleteType type, DeleteReason reason, bool* ok = nullptr);
    /// @return false if the actor is already being deleted.
    bool deleteAndEmit(int emit_type);

    // 0x00000071011c7444
    /// @param vel,ang_vel Optional
    void setVelocity(const sead::Vector3f* vel, const sead::Vector3f* ang_vel);
    // 0x00000071011dae64
    /// Sets the velocity of the main body and of the character controller.
    void setBodyVelocityMaybe(const sead::Vector3f& vel, const sead::Vector3f& ang_vel);
    // 0x00000071011c88f8
    /// @param rotate,scale Optional
    void setTransformMaybe(const sead::Vector3f& translate, const sead::Vector3f* rotate,
                           const sead::Vector3f* scale);
    /// @param vel,ang_vel,scale Optional
    void setProperties(int x, const sead::Matrix34f& mtx, const sead::Vector3f* vel,
                       const sead::Vector3f* ang_vel, const sead::Vector3f* scale,
                       bool is_life_infinite, int i, int life) const;

    // FIXME: figure out return types, parameters and names
    virtual s32 getMaxLife();
    virtual Actor* m31();
    virtual Actor* m32() { return m31(); }
    virtual bool m33() { return false; }
    virtual void m34() {}
    virtual void m35();
    virtual void applyImpulse(const sead::Vector3f& impulse, const sead::Vector3f& pos, bool a3,
                              bool a4, bool a5) {
        sub_71011D8718(impulse, pos, false, false, a4, -1, a3, a5);
    }
    virtual f32 getGuardableAngle() { return 0.0f; }
    virtual f32 getMass();
    virtual bool m39() { return false; }
    virtual void* m40() { return nullptr; }
    virtual void m41(sead::Matrix34f* mtx);
    virtual void m42(const sead::Matrix34f& mtx) {}
    virtual void m43(bool a1) {}
    virtual void m44(phys::NavMeshCharacter* character);
    virtual phys::NavMeshCharacter* getNavMeshCharacter();
    virtual void* m46() { return nullptr; }
    virtual bool m47() { return false; }
    virtual Actor* m48() { return nullptr; }
    virtual bool isAlreadyHitOrLinkedActorBody(phys::RigidBody* body) { return false; }
    virtual bool isStruckByLightning();
    virtual void setIgnoreChemicalElements(bool ignore);
    virtual bool getChemicalPos(sead::Vector3f* pos, Chemical* chemical);
    virtual bool m53();
    virtual void killWithDropsAndEffects(int emit_type);
    virtual bool receivesStasisDamage() { return false; }
    virtual bool m56(sead::Vector3f* pos) { return x_18(pos); }
    virtual bool m57() { return mActorFlags2.isOn(ActorFlag2::_40); }
    virtual void onPreFadeOutDelete();
    virtual void onFadeOutSleep();
    virtual void m60();
    virtual void m61(f32 opacity) {}
    virtual bool shouldUnload(void* x) { return shouldUnloadBecauseOfDistance(x); }
    virtual void enterCalcSetup() {}
    virtual void onEnterCalcInit();
    virtual void updateLodStuff() {}
    virtual void m66() {}
    virtual bool m67() { return true; }
    virtual void m68();
    virtual void preCalc();
    virtual void m70() {}
    virtual void postCalc();
    virtual void m72() {}
    virtual void postSensorCalc() {}
    virtual void m74();
    virtual void m75();
    virtual void preCalcBegin(VFR::ScopedDeltaSetter* setter) {}
    virtual void m77() {}
    virtual void afterModelMatrixUpdate() {}
    virtual void m79() {}
    virtual bool m80() { return false; }
    virtual bool handleActorMessage(const Message* message);
    virtual int getCalcTiming() { return 0; }
    virtual bool m83() { return true; }
    virtual void updateMtxFromPhysics();
    virtual void setMtx(const sead::Matrix34f& mtx, bool set_directly, bool a3);
    virtual bool m86();
    virtual s32* getLife() { return nullptr; }
    virtual void m88();
    virtual void m89();
    virtual void m90();
    virtual void m91();
    virtual void onMaxPositionExceeded(phys::RigidBody* body);
    virtual void m93(int a1, float a2) {}
    virtual bool m94() { return false; }
    virtual s32 m95(s32 a1, s32 a2) { return a2; }
    virtual void m96(s32* a1, s32* a2) {
        *a1 = -1;
        *a2 = 0;
    }
    virtual Chemical* getChemicalStuff();
    virtual ActorWeapons* getWeapons() { return nullptr; }
    virtual PlayerArmors* getArmors() { return nullptr; }
    virtual HeldState* getHeldState() { return nullptr; }
    virtual PartsActorList* getPartsActorList() { return nullptr; }
    virtual int getExtraHeapSize() { return 0; }
    virtual void m103() {}
    void handleAck(const MessageAck& ack) override;
    int handleMessage(const Message* message) override;
    virtual bool m106() { return true; }
    virtual void m107();
    virtual void initMaterialAnim(void* arg);
    virtual s32 m109() { return 8; }
    virtual void m110(f32* a1, s32* a2);
    virtual void m111(f32* a1, s32* a2);
    virtual void m112(f32* a1, s32* a2);
    virtual void m113(f32* a1, s32* a2);
    virtual void m114() {}
    virtual void m115() {}
    virtual void updateASKeys() {}
    virtual void forwardEventJoinRequest(void* arg) {}
    virtual void m118(bool on);
    virtual phys::IkControllerBase* getIkController() { return nullptr; }
    virtual bool m120(const char* animation);
    virtual bool m121();
    virtual sead::Matrix34f m122();
    virtual bool m123() { return true; }
    virtual void onPlacementObjReset() {}
    virtual ActorAtkBase* getAtk() { return nullptr; }
    virtual ActorContactCollectorBase* getContactCollector() { return nullptr; }
    virtual IDamageManager* getDamageMgr() { return nullptr; }
    virtual uking::MagneComponent* getMagneComponent() { return nullptr; }
    virtual void* m129() { return nullptr; }
    virtual uking::act::RideInfo* getRideInfo() { return nullptr; }
    virtual uking::act::Rideable* getRideable() { return nullptr; }
    virtual uking::act::Rideable* getRideableUnchecked() { return nullptr; }
    virtual uking::act::RideableProcLink* getRiderLink() { return nullptr; }
    // FIXME: return type (uking::act::DropData?)
    virtual IDropData* getDropData() { return nullptr; }
    virtual uking::act::DieInfo* getDieInfo() { return nullptr; }
    virtual LifeRecoverInfo* getLifeRecoverInfo() { return nullptr; }
    virtual bool m137() { return false; }
    virtual bool m138() { return false; }
    virtual f32 m139();
    virtual bool m140() { return false; }
    virtual void* m141() { return nullptr; }
    virtual bool m142() { return false; }
    virtual void m143();
    virtual void m144();
    virtual void m145() {}
    virtual bool m146() { return false; }
    virtual void fixupLinkedActorArray(sead::PtrArray<Actor>* actors) {}

    bool get68f() const { return _68f; }
    s32 get720() const { return _720; }
    BaseProcLink& get738() { return _738; }
    const sead::BitFlag8& getSpecialJobTypesMaskOverride() const {
        return mSpecialJobTypesMaskOverride;
    }
    bool get690() const { return _690; }
    float get6f0() const { return _6f0; }
    void set686(s8 value) { _686 = value; }
    void set687() { _687 = true; }
    void set68d(u8 value) { _68d = value; }
    void increment720() { _720.increment(); }
    void decrement720() { _720.decrement(); }
    bool isSignalOn(s32 type) const { return mSignals.isOnBit(type); }
    ImpulseBaseProcLink* getImpulseBaseProcLink() const { return mImpulseBaseProcLink; }

    /// Finds a link that has this actor as its destination.
    map::ObjectLink* findPlacementLinkWithType(map::MapLinkDefType type) const;
    bool hasPlacementLinkForBasicSig() const;
    bool hasPlacementLinkWithTypeRemains() const;
    bool hasPlacementLinkWithTypeAxisY() const;
    bool hasPlacementLinkWithTypeNAxisY() const;
    bool hasPlacementLinkWithTypeFreeze() const;
    bool hasForbidAttentionLink() const;
    bool hasForbidAttentionLink_0() const;

    /// Checks whether an actor that is linked to this actor is emitting a signal.
    bool checkSignal(map::MapLinkDefType type) const;
    /// Checks whether an actor that this actor is linked to is emitting a signal.
    bool checkLinkSignal(map::MapLinkDefType type) const;
    void emitSignal(map::MapLinkDefType type, bool on);

    void emitBasicSigOn();
    void emitBasicSigOff();
    void emitSignalAxisYOn();
    void emitSignalAxisYOff();
    void emitSignalNAxisYOn();
    void emitSignalNAxisYOff();
    void emitGimmickSuccessSignalOn();
    void emitGimmickSuccessSignalOff();
    bool checkBasicSig() const;
    bool checkLinkBasicSig() const;
    /// @return -1 if the actor does not belong to any group.
    s32 getFieldBodyGroupId() const;
    bool checkRemainsSignal() const;
    bool checkAxisXSignal() const;
    bool checkAxisYSignal() const;
    bool checkAxisZSignal() const;
    bool checkNAxisXSignal() const;
    bool checkNAxisYSignal() const;
    bool checkNAxisZSignal() const;
    bool checkGimmickSuccessSignal() const;
    bool checkLinkGimmickSuccessSignal() const;
    bool checkVelocityControlSignal() const;
    bool checkFreezeSignal() const;
    bool checkForbidAttentionSignal() const;
    // 0x00000071011c8050
    void resetMubinBymlIter();
    // 0x00000071011c8088
    void unlinkPlacementObj();
    // 0x00000071011cd3a0
    bool shouldUnloadBecauseOfDistance(void* x);
    // 0x00000071011cc50c
    void handleModelFadeInOutAndFadeDelete();
    // 0x00000071011ccef0
    void checkDeleteDistanceAndDeleteIfNeeded();
    // 0x00000071011cc45c
    void emitSignalsOrDisappearEffectForDelete(int emit_type);
    // 0x0000007100ee788c
    void createDrops(s32 a1, bool a2);
    // 0x0000007100edd1d8
    s32 getMaxHp_() const;
    /// Detaches the actor from its placement object.
    void resetPlacementObj();

    void actorPhysicsSetFlag2();
    // 0x00000071011dae0c
    bool isMainBodyFixedMaybe() const;
    /// @return the previous body, or nullptr if the body cannot be used.
    // 0x00000071011db364
    phys::RigidBody* setMainBody(phys::RigidBody* body);
    // 0x00000071011db3b8
    phys::RigidBody* setTgtBody(phys::RigidBody* body);

    void logForEditor(const sead::SafeString& system, const sead::SafeString& message) const;
    bool isEditorNodeConnected() const;

    void setModelBindInfo(ActorBind* info);
    void resetModelBindInfo(ActorBind* info);
    bool isWaitRevivalForUsed() const;
    void setRevivalFlagForUsed(bool used);
    bool isWaitRevivalForDrop() const;
    void setRevivalFlagForDrop(bool dropped);
    void setFlag0x40();
    // 0x00000071011db138
    void setFlag1();
    // 0x00000071011c7a98
    bool checkFlag8() const;
    // 0x00000071011ce204
    void set6f0(f32 value);
    // 0x00000071011dafb4
    void setWaterMaterialMaybe(s32 material, s32 sub_material);
    void decrementSkipJobPushTimer();
    void x_5();
    /// Emits a signal when the actor has stopped moving.
    void x_13();
    void x_16();
    // 0x00000071011c5c4c
    bool sub_71011C5C4C() const;
    // 0x00000071011c7990
    bool sub_71011C7990() const;
    // 0x00000071011cddcc
    bool sub_71011CDDCC() const;
    // 0x00000071011d7790
    bool sub_71011D7790() const;
    // 0x00000071011d8f44
    bool sub_71011D8F44();
    /// @param force Whether to set the value even if the property is not assigned
    // 0x00000071011cbc28
    bool sub_71011CBC28() const;
    // 0x00000071011d8a34
    const Chemical* x_4(s32 idx) const;
    // 0x00000071011d8718
    void sub_71011D8718(const sead::Vector3f& impulse, const sead::Vector3f& pos, bool a3, bool a4,
                        bool a5, s32 a6, bool a7, bool a8);
    // 0x0000007100ee1d18
    bool sub_7100EE1D18();
    // 0x0000007100edd308
    /// @param level The level of the fire (between 1 and 5).
    s32 getBurnDamage(s32 level) const;
    // 0x00000071011cf108
    bool x_18(sead::Vector3f* pos) const;
    // 0x00000071011cea90
    bool sub_71011CEA90() const;
    // 0x00000071011d7e24
    void sub_71011D7E24();
    // 0x00000071011d7e68
    void sub_71011D7E68();
    // 0x0000007100ee9b68
    void sub_7100EE9B68(VFR::ScopedDeltaSetter* setter);
    // 0x00000071011db070
    void x_7();
    // 0x00000071011d722c
    void x_17(void* arg);
    // 0x00000071011c9880
    void x_15(void* a1, void* a2);
    // 0x00000071011c98f8
    void sub_71011C98F8();
    // 0x00000071011c9964
    void sub_71011C9964(Actor* other);
    // 0x00000071011c9a88
    /// @return nullptr if the actor does not have any animation.
    as::ASList* getASListIfValid() const;
    // 0x00000071011d57a8
    void sub_71011D57A8();
    // 0x00000071011d75cc
    void sub_71011D75CC();
    // 0x00000071011d7650
    void sub_71011D7650(BaseProc* proc);
    // 0x00000071011d76e0
    void sub_71011D76E0(const ActorLinkConstDataAccess& accessor);
    // 0x00000071011d8a44
    Chemical* sub_71011D8A44(s32 idx) const;
    // 0x00000071011d8a54
    Chemical* sub_71011D8A54(const sead::SafeString& name) const;
    // 0x00000071011da69c
    bool isInSameGenGroupMaybe(const Actor* other) const;
    // 0x00000071011da808
    bool sub_71011DA808(const ActorLinkConstDataAccess& accessor) const;
    // 0x00000071011dabc0
    /// Adds the bodies that are selected by the flags to the physics world.
    void addBodiesToWorld(const sead::BitFlag8& flags);
    // 0x00000071011d7eac
    bool x_20(phys::RigidBody* body) const;
    // 0x00000071011cede0
    void x_0(const gsys::BoneAccessKey& key, const sead::Vector3f& offset, bool use_offset,
             sead::Vector3f* pos);
    // 0x00000071011c7128
    void initAttentionBoneKeys(bool a1);
    void searchBone(gsys::BoneAccessKey* key, const char* name) const;
    /// @return -1 if the actor is not in water.
    f32 getDepthInWater() const;
    void updateModelOpacity();
    // 0x00000071011c4ef4
    bool sub_71011C4EF4();
    // 0x00000071011d55a8
    bool sub_71011D55A8(void* data, sead::Heap* heap);
    /// All parameters are optional.
    // 0x00000071011c7020
    void setTransform(const sead::Vector3f* pos, const sead::Matrix33f* rotation,
                      const sead::Vector3f* scale);
    // 0x00000071011c75d4
    void sub_71011C75D4();
    // 0x00000071011c8ba4
    void sub_71011C8BA4(u32 value);
    // 0x00000071011cb390
    void updatePhysicsMtx();
    // 0x00000071011cb480
    bool areMtxAndHomeMtxPosDesynced() const;
    // 0x00000071011cc2d4
    bool handleFadeoutDelete(DeleteReason reason);
    void emitSignalsOnDeleteForAreaOrTag();
    // 0x00000071011cdcd0
    void attentionStuff();
    // 0x00000071011ced70
    void sub_71011CED70(gsys::Model* model);
    bool initPhysicsConstraints(sead::Heap* heap);
    // 0x00000071011db1e4
    const sead::SafeString& getGrabNode(s32 slot) const;
    /// @return the name of the last spine bone.
    // 0x00000071011db280
    const sead::SafeString& getHeadBoneNameMaybe() const;
    // 0x00000071011d6cbc
    void emitDisappearEffect();
    void onDeleted(int type);
    // 0x00000071011cfa74
    void updateMainBodyCenter();
    void updateTgtBodyCenter();
    // 0x00000071011d7ec4
    void updateBodyCenter(phys::RigidBody* body);
    // 0x00000071011c9710
    void updateVelocityStuff();
    // 0x00000071011c99dc
    void x_14(bool a1);
    // 0x00000071011d8048
    bool x_8(bool a1);
    // 0x00000071011d49c8
    void initDropData();
    // 0x00000071011cc238
    void deleteIfDeleteType2();
    // 0x00000071011ccc68
    void deleteIfPlacementStuff();
    // 0x00000071011c7948
    void registerToEventFlowMgr();
    void setMtxAndScale(const u32& hash_id, const sead::Matrix34f& mtx, const sead::Vector3f& scale,
                        phys::StaticCompoundRigidBodyGroup* const& field_body_group);
    // 0x0000007100ee6974
    void x_57(Actor* actor);
    void xlinkEventOn(u32 property_idx, s32 value, bool force);

    /// Sends a message to every actor that is linked to this one.
    /// @param list_idx The list that is used to keep track of actors that were already visited
    /// @param name Optional. If specified, only the actors with that name receive the message.
    void sendMessageToLinkedActors(s32 list_idx, MessageTransceiverBase* sender, u32 link_arrays,
                                   u32 directions, MessageType type, void* user_data,
                                   const sead::SafeString* name);

    void addBoneHandle(BoneHandleBase* handle, bool sorted);
    void removeBoneHandle(BoneHandleBase* handle);

    /// @param scale Optional
    void setMatrix(const sead::Matrix34f& mtx, const sead::Vector3f* scale);
    /// @return false if the model does not have such a bone.
    // 0x00000071011d57f8
    bool getBoneWorldMtx(sead::Matrix34f* mtx, const sead::SafeString& bone_name) const;
    // 0x00000071011cedc4
    bool getAttentionInfo(res::ModelList::AttentionInfo* info) const;
    void setPhysicsMtx(const sead::Matrix34f& mtx);
    // 0x00000071011dac3c
    void sub_71011DAC3C(s32 a1, bool a2);
    void setHomeMtx(const sead::Matrix34f& mtx);
    void clearFadeInCreate();
    void fadeOutSleep(SleepWakeReason reason);
    // 0x00000071011cbe70
    void fadeInWakeUp(SleepWakeReason reason);
    void becomePreActor(bool a1, bool a2);
    void emitDeadUpLifeZeroAndSetRevival();
    void getHomePos(sead::Vector3f* pos) const;
    BoneControl* getBoneControlImpl() const;
    BoneControlSpine* getBoneControlSpine() const;
    xlink::XLink* getXLink() const { return mXLink; }

    void setStasisFlag(StasisFlag flags);
    void resetStasisFlag(StasisFlag flags);

    void setMtxDirect(const sead::Matrix34f& mtx) {
        mMtx = mtx;
        nullsub_4648();
    }
    // 0x00000071011c88bc
    void nullsub_4648();
    void nullsub_4649();  // Some kind of logging which has been excluded from the build?

    const PhysicsConstraints& getConstraints() const { return mConstraints; }
    sead::TypedBitFlag<ActorFlag2>& getActorFlags2() { return mActorFlags2; }
    const sead::TypedBitFlag<ActorFlag2>& getActorFlags2() const { return mActorFlags2; }
    const sead::TypedBitFlag<ActorFlag2>& getActorFlags2Prev() const { return mActorFlags2Prev; }

    void* get1a0() const { return _1a0; }
    phys::Material getWaterMaterialMaybe() const { return _6fc; }
    s32 get6fc() const { return _6fc; }
    s32 getWaterSubMaterialMaybe() const { return _700; }
    /// @return the distance between the surface of the water and the actor.
    f32 getWaterDepthMaybe() const {
        if (!_68f)
            return 0.0f;
        sead::Vector3f pos;
        mMtx.getTranslation(pos);
        return _6f0 - pos.y;
    }
    sead::BitFlag16& getDrawDistanceFlags() { return mDrawDistanceFlags; }

    void onAiEnter(const char* name, const char* context);

    static constexpr size_t getCreatorListNodeOffset() {
        return offsetof(Actor, mCreatorActorListNode);
    }

protected:
    PreDeletePrepareResult prepareForPreDelete_() override;
    void destruct_(int should_destruct) override;
    void onDeleteRequested_(DeleteReason reason) override;
    void onSleepRequested_(SleepWakeReason reason) override;
    void onWakeUpRequested_(SleepWakeReason reason) override;
    bool startPreparingForPreDelete_() override;
    void onEnterDelete_() override;
    void preDelete1_() override {}
    void finalizeInit_(InitContext* context) override;
    void onEnterCalc_() override;
    void onEnterSleep_() override;
    void preDelete3_(const PreDeleteArg& arg) override;
    bool shouldClearStateFlag4000_() override;
    bool shouldSkipJobPush_(JobType type) override;
    void onJobPush1_(JobType type) override;
    void onJobPush2_(JobType type) override;
    void afterUpdateState_() override;
    bool canWakeUp_() override;
    IsSpecialJobTypeResult isSpecialJobType_(JobType type) override;

    friend class ActorCreator;

    struct Unk1 {
        Actor* actor;
        u32 _4;
    };

    // FIXME: rename
    void job0_1();
    void job0_2();
    void job1_1();
    void job1_2();
    void job2_1();
    void job2_2();
    void job4();

    /* 0x190 */ sead::Atomic<phys::RigidBody*> mMainBody = nullptr;
    /* 0x198 */ sead::Atomic<phys::RigidBody*> mTgtBody = nullptr;
    /* 0x1a0 */ void* _1a0 = nullptr;
    /* 0x1a8 */ evt::EventFlowActorSlot* mEventFlowActorSlot = nullptr;
    /* 0x1b0 */ Unk1 mUnk1;
    /* 0x1c0 */ u32 _1c0 = 3;

    /* 0x1c8 */ BaseProcJobHandlerDualT<Actor> mJob0{this, &Actor::job0_1, &Actor::job0_2};
    /* 0x238 */ BaseProcJobHandlerDualT<Actor> mJob1{this, &Actor::job1_1, &Actor::job1_2};
    /* 0x2a8 */ BaseProcJobHandlerDualT<Actor> mJob2{this, &Actor::job2_1, &Actor::job2_2};
    /* 0x318 */ BaseProcJobHandlerT<Actor> mJob4{this, &Actor::job4};

    /* 0x368 */ sead::ListNode mActiveActorListNode;
    /* 0x378 */ sead::ListNode mActorsThatLostPlacementObjListNode;
    /* 0x388 */ sead::ListNode mVillagerListNode;

    /* 0x398 */ sead::Matrix34f mMtx = sead::Matrix34f::ident;
    /* 0x3c8 */ sead::Matrix34f* mPhysicsMtx = nullptr;
    /* 0x3d0 */ sead::Matrix34f mHomeMtx = sead::Matrix34f::ident;
    /* 0x400 */ sead::Vector3f mVelocity{0, 0, 0};
    /* 0x40c */ sead::Vector3f mAngVelocity{0, 0, 0};
    /* 0x418 */ sead::Vector3f mScale{1, 1, 1};
    /* 0x424 */ float mDispDistanceSq;
    /* 0x428 */ float mDeleteDistanceSq = -1.0;
    /* 0x42c */ float mLoadDistance = -1.0;
    /* 0x430 */ sead::Vector3f mPreviousPos{0, 0, 0};
    /* 0x43c */ sead::Vector3f mPreviousPos2{0, 0, 0};
    /* 0x448 */ sead::Vector3f _448{0, 0, 0};
    /* 0x454 */ sead::Vector3f _454{0, 0, 0};
    /* 0x460 */ sead::Vector3f _460{0, 0, 0};
    /* 0x46c */ sead::Vector3f _46c{0, 0, 0};
    /* 0x478 */ sead::Vector3f _478;
    /* 0x484 */ sead::Vector3f mPreviousPos3{0, 0, 0};
    /* 0x490 */ float _490 = 0.0;
    /* 0x494 */ float _494 = 0.0;
    /* 0x498 */ gsys::BoneAccessKey mLookAtBoneKey;
    /* 0x49c */ gsys::BoneAccessKey mCursorAIInfoBaseBoneKey;
    /* 0x4a0 */ gsys::BoneAccessKey mCutTargetBoneKey;
    /* 0x4a4 */ gsys::BoneAccessKey mGameCameraBoneKey;
    /* 0x4a8 */ gsys::BoneAccessKey mBowCameraBoneKey;
    /* 0x4ac */ gsys::BoneAccessKey mAttackTargetBoneKey;
    /* 0x4b0 */ gsys::BoneAccessKey mAtObstacleChkBoneKey;
    /// The center of the AABB of the main body.
    /* 0x4b4 */ sead::Vector3f mMainBodyCenter{0, 0, 0};
    /// The center of the AABB of the target body (or the position of the actor).
    /* 0x4c0 */ sead::Vector3f mTgtBodyCenter{0, 0, 0};

    /* 0x4d0 */ ActorBind* mModelBindInfo = nullptr;
    /* 0x4d8 */ BoneHandleBase* mBoneHandles = nullptr;
    /* 0x4e0 */ gsys::Model* mModel = nullptr;
    /* 0x4e8 */ float _4e8 = 1.0;
    /* 0x4ec */ float mStartModelOpacity = 0.0;
    /* 0x4f0 */ float _4f0 = 1.0;
    /* 0x4f4 */ float _4f4 = 0.0;
    /* 0x4f8 */ float _4f8 = 0.0;
    /* 0x4fc */ float _4fc = 0.0;
    /* 0x500 */ sead::BoundBox3f mAabb{sead::Vector3f::zero, sead::Vector3f::zero};

    /* 0x518 */ sead::TypedBitFlag<ActorFlag2> mActorFlags2{};
    /* 0x51c */ sead::TypedBitFlag<ActorFlag2> mActorFlags2Prev{};
    /* 0x520 */ util::AtomicLongBitFlag<64, ActorFlag> mActorFlags{};

    /* 0x528 */ PhysicsUserTag mPhysicsUserTag{this};
    /* 0x540 */ sead::Atomic<bool> _540 = false;

    /* 0x548 */ AwarenessSourceHolder* mAwarenessSourceHolder = nullptr;
    /* 0x550 */ AwarenessInstance* mAwareness = nullptr;
    /* 0x558 */ ai::RootAi* mRootAi = nullptr;
    /* 0x560 */ as::ASList* mASList = nullptr;
    /* 0x568 */ xlink::XLink* mXLink = nullptr;
    /* 0x570 */ ActorParam* mActorParam = nullptr;
    /* 0x578 */ phys::InstanceSet* mPhysics = nullptr;
    /* 0x580 */ PhysicsConstraints mConstraints;
    /* 0x598 */ Unk3* _598 = nullptr;
    /* 0x5a0 */ ActorBoneControl* mBoneControl = nullptr;
    /* 0x5a8 */ phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup = nullptr;
    /* 0x5b0 */ Unk5* _5b0 = nullptr;
    /* 0x5b8 */ sead::Heap* mDualHeap = nullptr;   // TODO: rename
    /* 0x5c0 */ sead::Heap* mDualHeap2 = nullptr;  // TODO: rename
    /* 0x5c8 */ sead::Heap* mHeap = nullptr;       // TODO: rename
    /* 0x5d0 */ ActorUniqueName* mUniqueName = nullptr;
    /* 0x5d8 */ ActorAttention* mAttention = nullptr;
    /* 0x5e0 */ ActorMessageTransceiver mMsgTransceiver{*this, this};
    /* 0x638 */ Schedule* mSchedule = nullptr;

    /* 0x640 */ u32 mHashId = 0;
    /* 0x648 */ map::MubinIter mMapObjIter;

    /* 0x658 */ xlink2::Handle _658;
    /* 0x668 */ xlink2::Handle _668;
    /* 0x678 */ res::Handle* mModelResMaybe = nullptr;
    /* 0x680 */ u8 _680 = 0;
    /* 0x681 */ u8 _681 = 0;
    /* 0x682 */ u8 _682 = 0;
    /* 0x683 */ s8 _683 = 0;
    /* 0x684 */ u8 mSkipJobPushTimer = 0;
    /* 0x685 */ sead::BitFlag8 mSpecialJobTypesMaskOverride;
    /* 0x686 */ s8 _686 = -1;
    /* 0x687 */ sead::Atomic<bool> _687 = false;
    /* 0x688 */ sead::Atomic<bool> mLifeInfiniteMaybe = false;
    /* 0x689 */ sead::Atomic<bool> _689 = false;
    /* 0x68a */ sead::Atomic<bool> _68a = false;
    /* 0x68b */ sead::Atomic<bool> mNoFadeInCreate = false;
    /* 0x68c */ sead::Atomic<bool> _68c = false;
    /* 0x68d */ sead::Atomic<u8> _68d = 0;
    /* 0x68e */ sead::Atomic<bool> _68e = false;
    /* 0x68f */ bool _68f = false;
    /* 0x690 */ bool _690 = false;
    /* 0x691 */ bool _691 = false;
    /* 0x694 */ sead::Atomic<int> mFadeOutDeleteType = 0;
    /* 0x698 */ sead::Atomic<u32> mFadeOutSleepFlags;
    /* 0x6a0 */ world::ActorWorldInfo* mWorldInfo = nullptr;
    /* 0x6a8 */ chm::ObjectSet* mChemical = nullptr;
    /* 0x6b0 */ reaction::ActorReactions* mReactions = nullptr;
    /* 0x6b8 */ Unk4* _6b8 = nullptr;
    /* 0x6c0 */ UMiiModelLink mUMiiModelLink{this};
    /* 0x6d0 */ float _6d0 = 0.0;
    /* 0x6d8 */ void* _6d8 = nullptr;
    /* 0x6e0 */ float _6e0 = 0.0;
    /* 0x6e4 */ float _6e4 = 0.0;
    /* 0x6e8 */ float _6e8 = -1.0;
    /* 0x6ec */ int _6ec = 0;
    /* 0x6f0 */ float _6f0 = -1.0;
    /* 0x6f4 */ float _6f4 = 0.0;
    /* 0x6f8 */ float _6f8 = 0.0;
    /* 0x6fc */ int _6fc = 0;
    /* 0x700 */ int _700 = 0;
    /* 0x708 */ ImpulseBaseProcLink* mImpulseBaseProcLink = nullptr;
    /* 0x710 */ sead::TypedBitFlag<StasisFlag> mStasisFlags;  // TODO: probably need to rename this
    /* 0x714 */ float mLodLoadDistanceMultiplier = 1.0;
    /* 0x718 */ float _718 = 0.0;
    /* 0x71c */ sead::BitFlag32 mSignals;
    /* 0x720 */ sead::Atomic<s32> _720 = 0;
    /* 0x728 */ void* _728 = nullptr;
    /* 0x730 */ u16 _730 = 0;
    /* 0x732 */ sead::BitFlag16 mDrawDistanceFlags;
    /* 0x738 */ BaseProcLink _738;
    /* 0x748 */ BaseProcLink mCreateArgBaseProcLink;
    /* 0x758 */ void* _758 = nullptr;
    /* 0x760 */ xlink2::Handle _760;
    /* 0x770 */ xlink2::Handle _770;
    /* 0x780 */ xlink2::Handle mSwordBlurHandle;
    /* 0x790 */ xlink2::Handle _790;
    /* 0x7a0 */ sead::Vector3f _7a0 = sead::Vector3f::zero;

    /* 0x7b0 */ ActorCreator* mCreator{};
    /* 0x7b8 */ sead::ListNode mCreatorActorListNode;
    /* 0x7c8 */ map::Object* mMapObject{};

    /* 0x7d0 */ const sead::Matrix34f* _7d0 = nullptr;
    /* 0x7d8 */ bool _7d8 = false;

    /* 0x7e0 */ ActorEditorNode mActorEditorNode;
    /* 0x810 */ sead::Buffer<void*> mUMiiBones;  // FIXME: type
    /* 0x820 */ mii::UMii* mUMii = nullptr;
    /* 0x828 */ mii::HylianInfo* mUMiiHylianInfo = nullptr;

    /* 0x830 */ float _830 = 1.0;
    /* 0x834 */ int _834 = 0;
    /* 0x838 */ int _838 = 0;

private:
    enum class HandleMessageResult {
        _0,
        _1,
        _2,
    };

    HandleMessageResult doHandleMessage_(const Message& message);
};
KSYS_CHECK_SIZE_NX150(Actor, 0x840);

BaseProcLink& getDummyBaseProcLink();

/// Keeps track of the actors that have already received a message from linked actors.
/// @return false if the BaseProc is already in the list.
bool addProcToMessageListMaybe(BaseProc* proc, s32 list_idx);

}  // namespace act

}  // namespace ksys
