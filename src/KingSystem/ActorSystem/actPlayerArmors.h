#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"

namespace uking::act {
class ArmorBase;
enum class ArmorEffect;
}  // namespace uking::act

namespace ksys::act {

class Actor;

/// Bonuses for wearing all pieces of an armor series.
enum class ArmorSetBonus : u32 {
    SwimDashStaminaUp = 0x1,
    _2 = 0x2,
    /// Heat resistance that does not require any piece of armor to have the effect.
    ResistHot = 0x4,
    Unfreezable = 0x8,
    Fireproof = 0x10,
    Unshockable = 0x20,
    NightSpeedUp = 0x40,
    BoneAttackUp = 0x80,
    ClimbJumpStaminaUp = 0x100,
    AncientProficiency = 0x400,
    _1000 = 0x1000,
    ChargeAttackStaminaUp = 0x40000,
    MasterSwordBeamUp = 0x80000,
};

/// Adds the bonuses of the specified armor series to the flags.
// 0x0000007100ee89f0
void getArmorSetFlags(sead::TypedBitFlag<ArmorSetBonus>* flags, const sead::SafeString& series);

// FIXME: figure out what this is. It only has a virtual destructor.
class PlayerArmorsBase {
public:
    virtual ~PlayerArmorsBase() = default;
};

/// The armor of a player (and other things that are worn, such as the Sheikah Slate).
/// See uking::act::ArmorSlot for the slots.
class PlayerArmors : public MessageTransceiverTxOnly::IHandler, public PlayerArmorsBase {
public:
    static constexpr s32 NumSlots = 6;

    explicit PlayerArmors(bool a1);
    ~PlayerArmors() override;

    void handleAck(const MessageAck& ack) override {}

    void setActor(Actor* actor);

    void deleteAll();

    /// Wakes up everything that is not a regular piece of armor.
    void wakeUpExtras();
    void sleepConductor();

    /// Starts using the armor actors that have finished loading.
    void updateRequestedArmors();
    /// Hides the parts of the player model that are covered by the armor.
    void updateHiddenMaterials();
    void updateSetSeriesType();

    void setArmor(s32 slot, uking::act::ArmorBase* armor, bool sleep);
    /// Creates an armor actor synchronously.
    void createArmor(s32 slot, const char* name, s32 dye_color, sead::Heap* heap, bool system_bits,
                     bool sleep_after_init);
    /// Creates an armor actor asynchronously.
    /// @param notify  Whether the player should be notified when the armor changes.
    void requestCreateArmor(s32 slot, const char* name, s32 dye_color, sead::Heap* heap,
                            bool notify);
    bool hasNoPendingRequest() const;

    /// @return -1 if the slot is empty or cannot be dyed.
    s32 getDyeColor(s32 slot);
    /// Gets the name of the armor, or the name of the default armor if the slot is empty.
    void getArmorName(s32 slot, sead::BufferedSafeString* name);
    s32 getNumDyeableArmors();
    /// @return whether the player is only wearing the default armor in at least one slot.
    bool isAnyArmorDefault();

    bool hasHeadMantle();
    s32 getHeadMantleType();
    bool isSelfMantleDisabled();
    s32 getUseMantleType();

    const sead::TypedBitFlag<ArmorSetBonus>& getSetBonuses() const;

    // Effect levels. The levels of all pieces of armor are added up.
    s32 getResistHotLevel();
    s32 getResistBurnLevel();
    s32 getResistColdLevel();
    s32 getResistFreezeLevel();
    s32 getResistElectricLevel();
    s32 getResistLightningLevel();
    s32 getSwimSpeedLevel();
    s32 getClimbSpeedLevel();
    s32 getAttackUpLevel();
    s32 getDefenceAddLevel();
    s32 getQuietnessLevel();
    s32 getSandMoveLevel();
    s32 getSnowMoveLevel();
    s32 getResistAncientLevel();
    s32 getClimbSpeedHorizontalOnlyLevel();

    // These only require one piece of armor to have the effect.
    bool hasAncientPowUpEffect();
    bool isClimbWaterfallEnabled();
    bool isSpinAttackEnabled();
    bool hasWakeWindArmorEffect();
    bool hasBeamPowerUpEffect();

    /// @return whether every piece of armor allows the set bonus to be active.
    bool isCompBonusEnabled();
    void getSeriesType(s32 slot, sead::BufferedSafeString* series);
    bool isSeriesType(s32 slot, const sead::SafeString& series);
    /// @return whether the player is wearing the Gerudo vai clothes, possibly with a matching
    ///         piece of armor from another series.
    bool isWearingGerudoCloth();
    void getHeadMaskType(s32 slot, sead::BufferedSafeString* type);

    void sleep(BaseProc::SleepWakeReason reason);
    void wakeUp(BaseProc::SleepWakeReason reason);

    /// Sends a message to the head, upper and lower armor.
    void sendMessage4000001();
    /// Changes whether the cloth of the head armor collides with the pod of the player and whether
    /// it is affected by the wind scale of the armor.
    /// @param force  Whether the cloth should be updated even if nothing has changed.
    void setPodCollisionEnabled(bool enabled, bool force);
    /// Calls Actor::x_17 on all armor actors.
    void sub_7100E31B9C(void* arg);

    BaseProcLink& getUpperArmorLink() { return mLinks.mBuffer[1]; }
    bool get133() const { return _133; }

private:
    void updateSetBonuses();
    s32 getEffectLevelSum(uking::act::ArmorEffect effect);

    /* 0x010 */ sead::SafeArray<BaseProcLink, NumSlots> mLinks;
    /* 0x070 */ sead::SafeArray<BaseProcHandle, NumSlots> mHandles;
    /// Slots for which the player will be notified when the armor changes.
    /* 0x0d0 */ sead::BitFlag8 mNotifySlots;
    /* 0x0d8 */ MessageTransceiverTxOnly mTransceiver{*this};
    /* 0x128 */ Actor* mActor = nullptr;
    /* 0x130 */ bool _130;
    /* 0x131 */ bool mIsPodCollisionEnabled = false;
    /* 0x132 */ bool mNeedsHiddenMaterialUpdate = false;
    /* 0x133 */ bool _133 = false;
    /* 0x134 */ sead::TypedBitFlag<ArmorSetBonus> mSetBonuses;
    /// The series type of the armor if all pieces of armor are from the same series.
    /* 0x138 */ sead::FixedSafeString<32> mSetSeriesType = sead::SafeString::cEmptyString;
};
KSYS_CHECK_SIZE_NX150(PlayerArmors, 0x170);

}  // namespace ksys::act
