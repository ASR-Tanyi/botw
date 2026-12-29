#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorAtk.h"
#include "Game/Actor/actActorContactCollector.h"
#include "Game/Actor/actDieInfo.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actHeldState.h"
#include "KingSystem/Physics/System/physContactDisableCallback.h"
#include "KingSystem/System/VFR.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking {
class MagneComponent;
}

namespace uking::act {

class DamageStatus;
class DropData;
class RagdollHelper;
struct RagdollDamageInfo;
class SpeedTerrorEmitter;

struct AttackImpulseParams {
    AttackImpulseParams(const sead::Vector3f& impulse_, const sead::Vector3f& pos_, void* a3,
                        bool a4, bool a5);

    sead::Vector3f impulse;
    sead::Vector3f pos;
    void* _18;
    bool _20;
    bool _21;
};
KSYS_CHECK_SIZE_NX150(AttackImpulseParams, 0x28);

/// An actor that can be damaged, carried and thrown.
class DynamicActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(DynamicActor, ksys::act::Actor)
public:
    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);

    explicit DynamicActor(const CreateArg& arg);
    ~DynamicActor() override;

    // region Accessors for other systems
    static bool actorAIGetBool(const ksys::act::ActorLinkConstDataAccess& accessor,
                               const sead::SafeString& key);
    static bool getBoolParam(const ksys::act::ActorLinkConstDataAccess& accessor,
                             const sead::SafeString& key);
    static bool isEnemyShownHappy(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isEnemyShownSit(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isEnemyShownNoise(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool checkDamageFlag16AtLevel(const ksys::act::ActorLinkConstDataAccess& accessor,
                                         s32 level);
    static bool checkDamageFlag4AtLevel(const ksys::act::ActorLinkConstDataAccess& accessor,
                                        s32 level);
    static bool isBgGroundHit(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isAtIgnoreObstacle(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isTgIgnoreObstacle(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasElementState(const ksys::act::ActorLinkConstDataAccess& accessor, s32 type);
    static bool hasAnyElementState(const ksys::act::ActorLinkConstDataAccess& accessor, u32 mask);
    static void attachGrabbedActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                   ksys::act::Actor* actor, s32 weapon_idx);
    static void setCarriedLinkActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                         ksys::act::Actor* carrier);
    static bool checkDamageMgrFlag210(const ksys::act::ActorLinkConstDataAccess& accessor, s32 bit);
    static s32 getDefenceAddLevel(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isFlag4Set(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isIgnoreDamageToObject(const ksys::act::ActorLinkConstDataAccess& accessor);
    // 0x00000071006e3fb4
    static bool isFlagA69Set(const ksys::act::ActorLinkConstDataAccess& accessor);
    // endregion

    ksys::act::Actor* m31() override;
    void applyImpulse(const sead::Vector3f& impulse, const sead::Vector3f& pos, bool a3, bool a4,
                      bool a5) override;
    ksys::act::Actor* m48() override;
    bool m53() override;
    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    void postSensorCalc() override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    bool handleActorMessage(const ksys::Message& message) override;
    s32* getLife() override { return &mLife; }
    ksys::act::HeldState* getHeldState() override { return &mHeldState; }
    s32 getExtraHeapSize() override;
    ksys::act::ActorAtkBase* getAtk() override { return mAtk; }
    ksys::act::ActorContactCollectorBase* getContactCollector() override {
        return mContactCollector;
    }
    ksys::act::IDamageManager* getDamageMgr() override { return mDamageMgr; }
    MagneComponent* getMagneComponent() override { return mMagneComponent; }
    ksys::act::IDropData* getDropData() override;
    DieInfo* getDieInfo() override { return &mDieInfo; }

    virtual f32 getFallHighestPosY() { return mFallHighestPosY; }
    virtual void clearElementState(s32 type) {}
    virtual void clearAllElementStates() {}
    virtual bool hasElementState(s32 type) { return false; }
    virtual bool hasAnyElementState(u32 mask) { return false; }
    virtual f32 getIceBreakDamageRatio() { return 1.0f; }
    virtual bool isIceBreakableByAtk() { return false; }
    virtual bool isElecCancelableByAtk() { return false; }
    virtual void initLife();
    virtual bool createDamageMgr(sead::Heap* heap);
    virtual void destroyDamageMgr();
    virtual DamageStatus* getElementState() { return nullptr; }
    virtual void calcDamage();
    virtual void updateMtxFromControllerMaybe() {}
    virtual bool isForceSmallRagdoll() { return false; }

    bool constructActorAtk(sead::Heap* heap);
    bool initRagdollHelper(sead::Heap* heap);
    bool initContactCollector(sead::Heap* heap);
    bool initDropData(sead::Heap* heap);
    void destroyActorAtk();
    void deleteRagdollHelper();
    void deleteDropData();
    void startRagdollBlowFromDamage(const RagdollDamageInfo& info);
    void getRagdollImpulseValuesMaybe(sead::Vector3f* values);
    f32 getRagdollImpulseTimeSecMaybe();
    void setRagdollMode(bool on);
    void setDamageFromNpcFlag(bool on);
    RagdollHelper* getRagdollHelper() const { return mRagdollHelper; }

protected:
    bool startPreparingForPreDelete_() override;
    void onDeleteRequested_(DeleteReason reason) override;
    void onSleepRequested_(SleepWakeReason reason) override;
    void onEnterDelete_() override;
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void onPreDeleteStart_(PrepareArg& arg) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    IsSpecialJobTypeResult isSpecialJobType_(ksys::act::JobType type) override;

    void calcRagdoll();
    void startPartialRagdoll(DamageManagerBase* damage_mgr);
    void linkGroupHandlers(ksys::phys::InstanceSet* physics);
    void setFlag8(bool on) {
        mDynamicActorFlags =
            on ? mDynamicActorFlags.getDirect() | 8 : mDynamicActorFlags.getDirect() & ~8;
    }

    struct UnkRequest {
        sead::CriticalSection cs;
        f32 _40 = -1.0f;
    };

    /* 0x840 */ DamageManagerBase* mDamageMgr = nullptr;
    /* 0x848 */ s32 mLife = 1;
    /* 0x850 */ ActorAtk* mAtk = nullptr;
    /* 0x858 */ ActorContactCollector* mContactCollector = nullptr;
    /* 0x860 */ f32 mFallHighestPosY = 0.0f;
    /* 0x868 */ RagdollHelper* mRagdollHelper = nullptr;
    /* 0x870 */ ksys::act::HeldState mHeldState{this};
    /* 0x9f0 */ UnkRequest _9f0;
    /* 0xa38 */ ksys::phys::ContactDisableCallback mContactDisableCallback;
    /* 0xa48 */ bool _a48 = false;
    /* 0xa50 */ MagneComponent* mMagneComponent = nullptr;
    /* 0xa58 */ SpeedTerrorEmitter* mSpeedTerrorEmitter = nullptr;
    /* 0xa60 */ DropData* mDropData = nullptr;
    /* 0xa68 */ sead::BitFlag8 mDynamicActorFlags;
    /* 0xa69 */ u8 _a69 = 0;
    /* 0xa70 */ sead::IDelegate1<AttackImpulseParams*>* mImpulseModifier = nullptr;
    /* 0xa78 */ DieInfo mDieInfo;
    /* 0xa80 */ ksys::act::BaseProcLink mParentActorLink;
    /* 0xa90 */ MessageReceiverSetParentActor mSetParentActorReceiver;
    /* 0xae0 */ MessageReceiverUnsetParentActor mUnsetParentActorReceiver;
    /* 0xb18 */ MessageReceiverSetActorFlag13Maybe mSetActorFlag13Receiver;
    /* 0xb50 */ MessageReceiverOnBoardMaybe mOnBoardReceiver;
};
KSYS_CHECK_SIZE_NX150(DynamicActor, 0xb90);

}  // namespace uking::act
