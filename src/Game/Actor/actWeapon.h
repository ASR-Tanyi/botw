#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadCriticalSection.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/Actor/actActorAtk.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
class InstParamPack;
namespace ai {
struct InlineParamPack;
}
}  // namespace ksys::act

namespace ksys::evt {
class OrderParam;
}

namespace ksys::res {
class GParamList;
class GParamListObjectWeaponCommon;
}

namespace ksys::act {
class ActorWeapons;
}

namespace uking {

// TODO: incomplete
class MagneComponent {
public:
    virtual void m0();
    virtual void m1();
    virtual bool m2();
    virtual void m3();
    virtual void m4();
    virtual void onActorInitMaybe(ksys::act::Actor* actor);
    virtual void m6();
    virtual void postCalcMaybe();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void destroy();

    // 0x00000071006e7be4
    bool handleActorMessage(const ksys::Message& message);
};

}  // namespace uking

namespace uking::ui {
class PouchItem;
}

namespace uking::act {

class ClothReactionUnit;
class DamageMgrWeapon;
class DropData;

enum class WeaponModifier : u32 {
    None = 0,
    /// Attack Up (swords and bows)
    AddAtk = 0x1,
    /// Durability Up
    AddLife = 0x2,

    /// Critical Hit (swords)
    AddCrit = 0x4,
    /// Long Throw (swords)
    AddThrow = 0x8,

    /// Multi-shot (bows)
    AddSpreadFire = 0x10,
    /// ??? (bows)
    AddZoomRapid = 0x20,
    /// Quick Shot (bows)
    AddRapidFire = 0x40,

    /// Unused bonus type (shields)
    AddSurfMaster = 0x80,
    /// Shield Guard Up (shields)
    AddGuard = 0x100,

    /// Whether this is a yellow tier (PoweredSharp) modifier.
    IsYellow = 0x80000000,
};

struct WeaponModifierRanges;

struct WeaponModifierInfo {
    WeaponModifierInfo() : value() {}
    explicit WeaponModifierInfo(const ui::PouchItem& item);
    void fromItem(const ui::PouchItem& item);

    int getAddLife() const;
    s32 getAddLifeValue() const { return flags.isOn(WeaponModifier::AddLife) ? value : 0; }
    s32 getAddAtk() const { return flags.isOn(WeaponModifier::AddAtk) ? value : 0; }
    s32 getAddGuard() const { return flags.isOn(WeaponModifier::AddGuard) ? value : 0; }
    f32 getThrowRate() const {
        return flags.isOn(WeaponModifier::AddThrow) ? value / 1000.0f : 1.0f;
    }
    f32 getRapidFireRate() const {
        return flags.isOn(WeaponModifier::AddRapidFire) ? value / 1000.0f : 1.0f;
    }
    static int getLifeMultiplier();

    void loadPorchSwordFlag(int idx);
    void loadPorchShieldFlag(int idx);
    void loadPorchBowFlag(int idx);

    void savePorchSwordFlag(int idx) const;
    void savePorchShieldFlag(int idx) const;
    void savePorchBowFlag(int idx) const;

    void loadEquipStandSwordFlag(int idx);
    void loadEquipStandShieldFlag(int idx);
    void loadEquipStandBowFlag(int idx);

    void saveEquipStandSwordFlag(int idx) const;
    void saveEquipStandShieldFlag(int idx) const;
    void saveEquipStandBowFlag(int idx) const;

    void addModifierParams(ksys::act::InstParamPack& params) const;
    void set(u32 type_, u32 value_);
    static void addModifierParams(WeaponModifierInfo* self, ksys::evt::OrderParam& params);
    static void addModifierParams(WeaponModifierInfo* self, ksys::act::ai::InlineParamPack& params);

    bool pickRandomBlueModifierAmiibo(const sead::SafeString& actor);
    bool pickRandomYellowModifierAmiibo(const sead::SafeString& actor);
    bool pickRandomModifierAmiibo(const WeaponModifierRanges& ranges);

    bool pickRandomModifier(const WeaponModifierRanges& ranges);

    bool pickRandomBlueModifierTbox(const sead::SafeString& actor);
    bool pickRandomYellowModifierTbox(const sead::SafeString& actor);

    bool pickRandomBlueModifierActor(const ksys::act::ActorLinkConstDataAccess& acc);
    bool pickRandomYellowModifierActor(const ksys::act::ActorLinkConstDataAccess& acc);

    void setModifier(WeaponModifier modifier, s32 value_) {
        flags.setDirect((flags.getDirect() & u32(WeaponModifier::IsYellow)) | u32(modifier));
        value = value_;
    }

    void setModifierFloat(WeaponModifier modifier, f32 value_) {
        flags.setDirect((flags.getDirect() & u32(WeaponModifier::IsYellow)) | u32(modifier));
        value = value_ * 1000.0f;
    }

    sead::TypedBitFlag<WeaponModifier> flags;
    s32 value;
};

struct WeaponModifierRanges {
    bool loadTierBlue(const sead::SafeString& actor);
    bool loadTierYellow(const sead::SafeString& actor);

    bool loadTierBlue(const ksys::res::GParamList& gparamlist);
    bool loadTierYellow(const ksys::res::GParamList& gparamlist);

    WeaponModifier getRandomModifier() const;
    bool isConfigValid() const;

    int addAtkMin = 0;
    int addAtkMax = 0;
    int addLifeMin = 0;
    int addLifeMax = 0;
    bool addCrit = false;
    int addGuardMin = 0;
    int addGuardMax = 0;
    float addThrowMin = 1.0;
    float addThrowMax = 1.0;
    bool addSpreadFire = false;
    bool addZoomRapid = false;
    float addRapidFireMin = 1.0;
    float addRapidFireMax = 1.0;
    bool addSurfMaster = false;
    bool isTierYellow = false;
};

enum class WeaponType {
    SmallSword = 0,
    LargeSword = 1,
    Spear = 2,
    Bow = 3,
    Shield = 4,
};

enum class AttackDirType {
    Invalid = -1,
    Upper = 0,
    Lower = 1,
    Left = 2,
    Right = 3,
    Stab = 4,
    Toss = 5,
    Clap = 6,
    Rush = 7,
    ShakeOff = 8,
    Dive = 9,
};

/// @return AttackDirType::Invalid if the name is unknown.
AttackDirType parseAttackDirType(const sead::SafeString* name);

/// Starts or ends an attack.
struct WeaponAttackRequest {
    s32 type = -1;
    /// See ksys::phys::AttackSensorInfo.
    s32 attack_flags = 0;
    f32 _8 = 1.0;
    f32 _c = 1.0;
    AttackDirType dir = AttackDirType::Invalid;
    sead::BitFlag8 _14 = 0;
    s32 _18 = 1;
    s32 _1c = 1;
    s32 _20 = 0;
    s32 _24 = 1;
    bool _28 = false;
};
KSYS_CHECK_SIZE_NX150(WeaponAttackRequest, 0x2c);

/// Requests an action such as shooting an arrow.
struct WeaponActionRequest {
    WeaponActionRequest() = default;
    WeaponActionRequest(const WeaponActionRequest&) = default;
    WeaponActionRequest& operator=(const WeaponActionRequest& other) {
        type = other.type;
        _4 = other._4;
        _30 = other._30;
        _34 = other._34;
        _38 = other._38;
        _8 = other._8;
        _14 = other._14;
        _20.operator=(other._20);
        _3c = other._3c;
        _40 = other._40;
        return *this;
    }

    /// Whether the type is 6 or 7.
    bool isShotMaybe() const { return (type | 1) == 7; }

    s32 type = -1;
    s32 _4 = 0;
    sead::Vector3f _8{0, 0, 0};
    sead::Vector3f _14{0, 0, 0};
    ksys::act::BaseProcLink _20;
    f32 _30 = 1.0;
    f32 _34 = 1.0;
    AttackDirType _38 = AttackDirType::Invalid;
    /// Whether _8 is valid.
    bool _3c = false;
    void* _40 = nullptr;
};
KSYS_CHECK_SIZE_NX150(WeaponActionRequest, 0x48);

class Weapon;

/// The energy used by weapons with a chemical effect (such as rods and the Thunderblade).
class WeaponChemicalEnergy {
public:
    void update(Weapon* weapon);
    bool hasEnoughForUse() const;
    f32 getMax() const;
    void consumeOnUse();
    void consume(f32 amount);
    void consumeAll();

    bool isEmpty() const { return mFlags.isOn(1); }

private:
    f32 getAmountUsed() const;

    Weapon* mWeapon;
    const ksys::res::GParamListObjectWeaponCommon* mParam;
    f32 mRecoverTimer;
    f32 mEnergy;
    sead::BitFlag8 mFlags;
};
KSYS_CHECK_SIZE_NX150(WeaponChemicalEnergy, 0x20);

class MessageReceiver8000033 : public MessageReceiver {
public:
    ~MessageReceiver8000033() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverWeaponHitNoDamage : public MessageReceiver {
public:
    ~MessageReceiverWeaponHitNoDamage() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

class MessageReceiverArrowHitShield : public MessageReceiver {
public:
    ~MessageReceiverArrowHitShield() override { ; }
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};

struct OpacityFadeRequest {
    f32 opacity = 0.0f;
    bool immediate = false;
};

struct MimicMaterialRequest {
    s32 type = 0;
    f32 intensity = 0.0f;
};

// TODO: incomplete
class Weapon : public ksys::act::WeaponBase {
    SEAD_RTTI_OVERRIDE(Weapon, ksys::act::WeaponBase)
public:
    struct DieInfo {
        bool _0 = false;
        s32 _4 = 0;
        s32 _8 = 0;
        u8 _c = 0;
    };

    explicit Weapon(const CreateArg& arg);
    ~Weapon() override;

    // region Accessors for other systems
    static const sead::SafeString&
    getWeaponSubType(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasParentActor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getShieldMirrorLevel(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isShield(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isBlunt(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isPikohan(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isWeakBreaker(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool
    isMasterSwordWithHolderAtFullLife(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getMasterSwordLifeClampedMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isHeldMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static WeaponType getWeaponType(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getArrowChargeRate(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getArrowReloadRate(const ksys::act::ActorLinkConstDataAccess& accessor);
    static const WeaponModifierInfo*
    getModifierInfo(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isEquipStatePending(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getAttackPower(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getGuardPowerWithModifierMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool x_1(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isTrueFormMasterSword(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasChemicalEnergyForUseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool checkForbidAttentionSignal(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isHitEnemy(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool x_2(const ksys::act::ActorLinkConstDataAccess& accessor);
    // 0x00000071002f06d0
    static void updateDamage(const ksys::act::ActorLinkConstDataAccess& accessor,
                             ksys::act::Actor* attacker, void* arg);
    static bool x_3(const ksys::act::ActorLinkConstDataAccess& accessor);
    static void setNoDrawTimerMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, s32 timer);
    // endregion

    using Actor::checkForbidAttentionSignal;
    using WeaponBase::hasParentActor;

    WeaponType getType() const { return mType; }
    ksys::act::Actor* getUnkFB8Actor() const {
        return sead::DynamicCast<ksys::act::Actor>(_fb8.getProc(nullptr, nullptr));
    }
    s32 getArrowStateMaybe() const { return mArrowStateMaybe; }

    s32 getMaxLife() override;
    ksys::act::IDropData* getDropData() override;
    bool requestEquip(s32 slot, ksys::act::Actor* actor, const char* hold_node,
                      const char* equip_node, bool x, bool y) override;
    bool requestUnequip() override;
    bool requestDrop(const sead::Vector3f& velocity, bool a2, bool a3,
                     ksys::act::WeaponDropOption* option, bool a5) override;
    bool requestDropAtPos(const sead::Vector3f& pos, const sead::Vector3f& velocity, bool a3,
                          bool a4, ksys::act::WeaponDropOption* option, bool a6) override;
    bool requestPorchDrop(const sead::Vector3f& pos, void* a2) override;
    bool requestThrowWithRawVelocity(const sead::Vector3f& velocity) override;
    bool isHeldMaybe() override;
    void notifyPlayerWeaponBroken() override;
    void onPickedUp(bool play_sound) override;
    bool isUnequipping() override;
    bool m196(sead::SafeString* name) override;
    void setThrowVelocity(const sead::Vector3f& velocity) override;
    bool hasChemicalEnergyForUse() override;
    bool m239() override;
    void calcPorchDropMtx(sead::Matrix34f* mtx, ksys::act::Actor* actor) override;
    void updateLifeAndSetBrokenFlag(ksys::act::Actor* attacker) override;
    void masterSwordReturnToForest() override;
    bool getArrowCount(s32* count) override;
    void addParentHorseRiderWeaponTransOffsetMaybe(sead::Vector3f* offset) override;
    bool isParentPlayerGrabHoldMaybe() override;
    bool isParentPlayerSquatting() override;
    bool isParentGuardianMini() override;
    bool getBindMyNodeName(sead::SafeString* name) override;
    f32 m139() override;
    bool isOnGround() override;
    bool isBgGroundHit() override;
    bool isPlayerControlled() override;
    bool isMeleeWeapon() const override;
    bool isSmallSword() const override;
    bool isLargeSword() const override;
    bool isSpear() const override;
    bool isShield() const override;
    bool isBow() const override;
    bool isBoomerang() const override;
    void getParentWeaponAffectRotOffsetShield(sead::Vector3f* offset) override;
    void getParentWeaponAffectTransOffsetShield(sead::Vector3f* offset) override;
    void getParentWeaponAffectRotOffsetBow(sead::Vector3f* offset) override;
    void getParentWeaponAffectTransOffsetBow(sead::Vector3f* offset) override;
    void getSquatPlayerHoldTransAddOffset(sead::Vector3f* offset) override;
    void getSquatPlayerHoldRotAddOffset(sead::Vector3f* offset) override;
    void getParentArmorAffectTransOffsetShield(sead::Vector3f* offset) override;
    void getParentArmorAffectRotOffsetShield(sead::Vector3f* offset) override;
    void detachFromParent() override;
    void setWakeUpState() override;
    void initMaybe() override;
    void updateMtxFromPhysics() override;
    bool handleActorMessage(const ksys::Message& message) override;
    void updatePositionMaybe() override;
    void getEquipRotOffset(sead::Vector3f* offset) override;
    void getEquipTransOffset(sead::Vector3f* offset) override;
    void getHoldRotOffset(sead::Vector3f* offset) override;
    void getHoldTransOffset(sead::Vector3f* offset) override;
    bool isShieldStowedOnPlayer() override;
    bool getParentPlayerEquipNodeName(sead::SafeString* name) override;
    bool isMasterSword() override;
    void getScale(sead::Vector3f* scale) override;
    bool shouldUnload(void* x) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    void onEnterDelete_() override;
    bool isActiveEventDemo000To002() override;
    bool hasHoldOffsetChanged() override;
    bool hasNockedArrow() override;
    bool shouldKeepChildBulletOnDelete(ksys::act::Actor* child) override;
    bool m226() override;
    s32* getLife() override { return &mLife; }
    ksys::act::ActorAtkBase* getAtk() override { return &mAtk; }
    ksys::act::ActorContactCollectorBase* getContactCollector() override {
        return mContactCollector;
    }
    ksys::act::IDamageManager* getDamageMgr() override;
    MagneComponent* m128() override { return mMagneComponent; }
    void* m135() override { return &mDieInfo; }
    bool m137() override { return m138(); }
    bool m138() override {
        return hasParent() && mRequest.data.type == RequestType::None && !mRequest.data._e1;
    }
    bool m142() override { return ksys::act::isEnemyProfile(&mParentLink); }
    bool isParentPlayer() override { return ksys::act::isPlayerProfile(&mParentLink); }
    bool isParentNpc() override { return ksys::act::isNPCProfile(&mParentLink); }
    bool m183() override { return mWeaponFlags.isOn(8); }
    bool m184() override { return mAttackRequest.data.type == 1; }
    bool m205() override { return mMagneComponent && mMagneComponent->m2(); }
    bool isFireGuarding() override { return mIsFireGuarding; }
    ksys::phys::RigidBody* getThrowRigidBody() override { return mThrowRigidBody; }
    bool m225() override { return _fd8; }
    void onHolderDeleteRequested(ksys::act::BaseProc* holder) override {
        if (mParentLink.hasProcById(holder))
            _f73 = true;
    }

    bool isTrueFormMasterSword();
    bool isThrowingBreakWeapon();
    bool bowHasArrowName();
    bool isBowMultiShot();
    s32 getBowLeadShotNum();
    bool isBowRapidFire();
    s32 getBowRapidFireNum();
    bool isZoomRapidBow();
    f32 getBowExtraDamageRatio();
    f32 getBowBaseAttackPowerRatio();
    f32 getSensorPower(const sead::BitFlag8& flags);
    s32 getSensorImpact(const sead::BitFlag8& flags);
    s32 getSensorAttackType();
    f32 getShieldSurfingFriction();
    s32 getAttackPower();
    s32 getEffectiveAttackPower(ksys::act::Actor* actor);
    const AttackDirType& getAttackDirTypeMaybe() const {
        return mActionRequest.data.type == 9 ? mActionRequest.data._38 : mAttackRequest.data.dir;
    }
    s32 getArrowDeletePercent();
    s32 getShieldGuardPower();
    bool isThrowingWeapon();
    // 0x00000071002edce8
    bool isDreadActorMaybe(ksys::act::Actor* actor);
    f32 getThrowDistWithModifier();
    bool isMasterSwordWithHolderAtFullLife();
    f32 getMasterSwordHolderLifeClamped();
    void setChemicalRequest(const s32& request);
    void setMimicMaterialRequest(const MimicMaterialRequest& request);
    void requestOpacityFade(const OpacityFadeRequest& request);
    bool hasAttackInfoMaybe();
    bool isGuardMaybe();
    bool isGuardJustMaybe();
    bool hasArrowToShoot();
    bool isNotPlayerBowOrHasArrowName();
    bool getArrowName(sead::BufferedSafeString* name);
    const sead::Vector3f& getAttackDirMaybe();
    const sead::Vector3f& getAttackPosMaybe();
    bool hasAttackPosMaybe();
    bool isBowGuardPierce();
    f32 getBowArrowFirstSpeed();
    f32 getBowArrowAcceleration();
    f32 getBowArrowStabilitySpeed();
    f32 getBowArrowGravityPerFrameMaybe();
    f32 getBowArrowFallAcceleration();
    f32 getBowArrowFallStabilitySpeed();
    ksys::act::ActorWeapons* getParentActorWeapons();

    void setActionRequest(const WeaponActionRequest& request);
    void setAttackRequest(const WeaponAttackRequest& request);
    void setStateRequestMaybe(const s32& state);
    void updateLifeMaybe(ksys::act::Actor* attacker);
    void onBreak();
    void resetAtkBodies(bool x);
    void initAtkBodies(bool x);
    bool willBreakOnNextAttack();
    void sendGetWeaponMsgToParentPlayer();
    bool isParentPlayerFlagMaybe();
    f32 getWeaponLength();
    f32 getJustAvoidAcceptRange(bool is_player);
    void updateNoStrikeLightningFromParent();
    void applyPendingChemicalState();
    void doAttackMaybe();
    void cutGrassOnAttack();
    void doAttackMaybe_inner0();
    void doAttackMaybe_inner1();
    void addMainBodyToWorld();
    void updateScaleForBoundNpcOrEnemy();
    void syncChemicalStateFromParent(ksys::act::Chemical* parent_chemical);
    void setAttackSensorParams(u32 flags, AttackDirType dir, const sead::BitFlag8* x, s32 a4,
                               s32 a5, f32 power, f32 scale);
    void setDamage(s32 damage);
    bool isChemicalObjectActiveMaybe();
    u32 getFlags(const u32& flags);
    void syncModelStateFromParent();
    void setModelColor(const sead::Color4f& color);
    void setModelOpacityWithArrow(f32 opacity);
    void setModelOpacityImmediate(f32 opacity);
    void setModelIceRatio(f32 ratio);
    void setWarpEffectValueWithArrow(f32 value);
    void applyOpacityFadeRequest();
    bool getPlayerAttentionTargetEnemyMaybe(ksys::act::BaseProcLink* target);
    void launchElectricWaterBallAtHitTarget(ksys::act::Actor* attacker);
    bool getMainBodyMaterialMask(ksys::phys::MaterialMask* mask);
    static s32 getGlobalWeaponRickeyLife();

    f32 calcThrowDistance(const sead::Vector3f& dir);
    void prepareDrop(const sead::Vector3f& velocity, bool a2, bool a3,
                     ksys::act::WeaponDropOption* option, bool a5);

    bool checkFlag40Maybe() const { return mWeaponFlags.isOn(0x40); }
    const WeaponActionRequest& getActionRequest() const { return mActionRequest.data; }
    const WeaponAttackRequest& getAttackRequest() const { return mAttackRequest.data; }
    WeaponChemicalEnergy* getChemicalEnergy() const { return mChemicalEnergy; }
    bool isThrownMaybe() const {
        return mWeaponFlags.isOn(2) && mCurrentAtkBody == mPlayerAtkBodyMaybe;
    }
    bool hasShotArrowMaybe() const { return mActionRequest.data.isShotMaybe() && !_d58; }
    bool isArrowLoadingOrNocked();
    bool isIgnitable();
    bool isElectrifiable();
    bool isBurning();
    bool isMagicFireObj();

    /// Removes the thrown body from the world if the weapon is broken.
    virtual void removePhysicsBodyIfBroken();
    virtual void breakIfNeeded();

private:
    /// A request that can be made by any thread. It is processed when the weapon is updated.
    template <typename T>
    struct AsyncRequest {
        sead::CriticalSection cs;
        T data{};
        bool requested = false;
    };

    struct UnkD18 {
        ~UnkD18() { handle.deleteProc(); }

        ksys::act::BaseProcHandle handle;
    };

    struct UnkF78 {
        void reset();

        explicit UnkF78(Weapon* weapon_) : weapon(weapon_) {}

        Weapon* weapon;
        s32 _8 = -1;
        s32 _c = -1;
        bool _10 = false;
        bool _11 = false;
    };

    /// @return the nocked arrow if this is a bow that has one.
    ksys::act::Actor* getArrowActor();
    void invokedEmitBlinkEffect(ksys::act::Actor* actor);

    /* 0x0ab8 */ AsyncRequest<WeaponActionRequest> mActionRequest;
    /* 0x0b48 */ AsyncRequest<s32> mChemicalRequest{{}, -1};
    /* 0x0b90 */ AsyncRequest<MimicMaterialRequest> mMimicMaterialRequest;
    /* 0x0be0 */ AsyncRequest<WeaponAttackRequest> mAttackRequest;
    /* 0x0c50 */ AsyncRequest<s32> mStateRequest{{}, -1};
    /* 0x0c98 */ AsyncRequest<OpacityFadeRequest> mOpacityFadeRequest;
    /* 0x0ce8 */ s32 _ce8 = 0;
    /* 0x0cec */ s32 mNoDrawTimerMaybe = -1;
    /* 0x0cf0 */ WeaponType mType = WeaponType(-1);
    /* 0x0cf4 */ s32 _cf4 = 0;
    /* 0x0cf8 */ AttackDirType _cf8 = AttackDirType::Invalid;
    /* 0x0cfc */ sead::BitFlag8 _cfc = 0;
    /* 0x0d00 */ f32 _d00 = 1.0f;
    /* 0x0d04 */ f32 _d04 = 1.0f;
    /* 0x0d08 */ bool _d08 = false;
    /* 0x0d09 */ bool _d09 = false;
    /* 0x0d0c */ s32 _d0c = 1;
    /* 0x0d10 */ s32 _d10 = 1;
    /* 0x0d14 */ s32 _d14 = 1;
    /* 0x0d18 */ UnkD18 _d18;
    /* 0x0d28 */ s32 _d28 = 0;
    /* 0x0d30 */ UnkD18* mBulletHandle = nullptr;
    /* 0x0d38 */ WeaponChemicalEnergy* mChemicalEnergy = nullptr;
    /* 0x0d40 */ void* _d40 = nullptr;
    /* 0x0d48 */ f32 _d48 = -1.0f;
    /* 0x0d4c */ s32 mLife = 0;
    /* 0x0d50 */ s32 _d50 = -1;
    /* 0x0d54 */ s32 mArrowStateMaybe = 0;
    /* 0x0d58 */ bool _d58;
    /* 0x0d5c */ sead::Vector3f _d5c;
    /* 0x0d68 */ ksys::phys::RigidBody* mCurrentAtkBody = nullptr;
    /* 0x0d70 */ ksys::phys::RigidBody* mPlayerAtkBodyMaybe = nullptr;
    /* 0x0d78 */ ksys::phys::RigidBody* mAtkBodyMaybe = nullptr;
    /* 0x0d80 */ ksys::phys::RigidBody* mNpcAtkBodyMaybe = nullptr;
    /* 0x0d88 */ void* _d88 = nullptr;
    /* 0x0d90 */ MagneComponent* mMagneComponent = nullptr;
    /* 0x0d98 */ ksys::act::ActorContactCollectorBase* mContactCollector = nullptr;
    /* 0x0da0 */ ActorAtk mAtk;
    /* 0x0e20 */ void* _e20 = nullptr;
    /* 0x0e28 */ DamageMgrWeapon* mDamageMgr = nullptr;
    /* 0x0e30 */ sead::Delegate1<Weapon, ksys::act::Actor*> mEmitBlinkEffectDelegate;
    /* 0x0e50 */ sead::BitFlag16 mWeaponFlags;
    /* 0x0e52 */ sead::BitFlag16 mWeaponFlags2;
    /* 0x0e58 */ sead::SafeString _e58;
    /* 0x0e68 */ sead::SafeString _e68;
    /* 0x0e78 */ MessageReceiverRepairWeapon mRepairReceiver;
    /* 0x0eb0 */ MessageReceiver8000033 _eb0;
    /* 0x0ee8 */ MessageReceiverWeaponHitNoDamage mHitNoDamageReceiver;
    /* 0x0f20 */ MessageReceiverArrowHitShield mArrowHitShieldReceiver;
    /* 0x0f58 */ bool mIsFireGuarding = false;
    /* 0x0f59 */ bool _f59 = false;
    /* 0x0f60 */ ksys::act::BaseProcLink _f60;
    /* 0x0f70 */ bool _f70 = false;
    /* 0x0f71 */ bool _f71 = false;
    /* 0x0f72 */ u8 _f72;
    /* 0x0f73 */ bool _f73 = false;
    /* 0x0f78 */ UnkF78 _f78;
    /* 0x0f90 */ DropData* mDropData = nullptr;
    /* 0x0f98 */ WeaponModifierInfo mModifierInfo;
    /* 0x0fa0 */ u64 _fa0 = 0;
    /* 0x0fa8 */ f32 _fa8 = -1.0f;
    /* 0x0fac */ bool _fac = false;
    /* 0x0fb0 */ s32 _fb0 = 0;
    /* 0x0fb8 */ ksys::act::BaseProcLink _fb8;
    /* 0x0fc8 */ bool _fc8 = false;
    /* 0x0fc9 */ bool _fc9 = false;
    /* 0x0fca */ bool _fca = false;
    /* 0x0fd0 */ ksys::phys::RigidBody* mThrowRigidBody = nullptr;
    /* 0x0fd8 */ bool _fd8 = false;
    /* 0x0fe0 */ ClothReactionUnit* mClothReactionUnit = nullptr;
    /* 0x0fe8 */ bool _fe8 = false;
    /* 0x0fec */ f32 mPrevSpeed = 0.0f;
    /* 0x0ff0 */ xlink2::HandleSLink mSoundHandle;
    /* 0x1000 */ f32 _1000 = 0.0f;
    /* 0x1004 */ f32 _1004 = 0.0f;
    /* 0x1008 */ DieInfo mDieInfo{};
    /* 0x1018 */ sead::Color4f mModelColor{0, 0, 0, 0};
    /* 0x1028 */ f32 mModelIceRatio = 0.0f;
    /* 0x102c */ f32 _102c = 0.0f;
    /* 0x1030 */ bool _1030 = false;
};
KSYS_CHECK_SIZE_NX150(Weapon, 0x1038);

}  // namespace uking::act
