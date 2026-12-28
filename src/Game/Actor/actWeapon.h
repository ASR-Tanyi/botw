#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"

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
}

namespace uking::ui {
class PouchItem;
}

namespace uking::act {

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
    s32 type;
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
    s32 type = -1;
    s32 _4 = 0;
    sead::Vector3f _8{0, 0, 0};
    sead::Vector3f _14{0, 0, 0};
    ksys::act::BaseProcLink _20;
    f32 _30 = 1.0;
    f32 _34 = 1.0;
    s32 _38 = -1;
    /// Whether _8 is valid.
    bool _3c = false;
    void* _40 = nullptr;
};
KSYS_CHECK_SIZE_NX150(WeaponActionRequest, 0x48);

// TODO: incomplete
class Weapon : public ksys::act::WeaponBase {
    SEAD_RTTI_OVERRIDE(Weapon, ksys::act::WeaponBase)
public:
    static WeaponType getWeaponType(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasParentActor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool checkForbidAttentionSignal(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasChemicalEnergyForUseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isHitEnemy(const ksys::act::ActorLinkConstDataAccess& accessor);

    WeaponType getType() const { return mType; }
    s32 getArrowStateMaybe() const { return mArrowStateMaybe; }

    void setActionRequest(const WeaponActionRequest& request);
    void setAttackRequest(const WeaponAttackRequest& request);
    void setStateRequestMaybe(const s32& state);

    bool checkFlag40Maybe() const { return mFlags.isOn(0x40); }
    bool isArrowLoadingOrNocked();
    bool isIgnitable();
    bool isElectrifiable();
    bool isBurning();
    bool isMagicFireObj();

private:
    /* 0xab8 */ u8 _ab8[0xcf0 - 0xab8];
    /* 0xcf0 */ WeaponType mType;
    /* 0xcf4 */ u8 _cf4[0xd54 - 0xcf4];
    /* 0xd54 */ s32 mArrowStateMaybe;
    /* 0xd58 */ u8 _d58[0xe50 - 0xd58];
    /* 0xe50 */ sead::BitFlag8 mFlags;
    /* 0xe51 */ u8 _e51[0x1038 - 0xe51];
};
KSYS_CHECK_SIZE_NX150(Weapon, 0x1038);

}  // namespace uking::act
