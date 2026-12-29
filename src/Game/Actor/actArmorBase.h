#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBoneCopyActorBind.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
class PlayerArmors;
}  // namespace ksys::act

namespace uking::act {

/// @return whether the player has been shown how to use any weapon.
bool isAnyWeaponGuideFlagSet();

/// A piece of armor (or something else that is worn, such as the Sheikah Slate).
class ArmorBase : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(ArmorBase, ksys::act::Actor)
public:
    explicit ArmorBase(const CreateArg& arg);
    ~ArmorBase() override;

    // region Accessors for other systems
    static s32 getDefenceAddLevel(const ksys::act::ActorLinkConstDataAccess& accessor);
    static const sead::SafeString&
    getSeriesType(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isCompBonusEnabled(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasHeadMantle(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getHeadMantleType(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSelfMantleDisabled(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getUseMantleType(const ksys::act::ActorLinkConstDataAccess& accessor);
    static const char* getEffectType(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// @return 0 if the armor does not have the specified effect.
    // 0x0000007100e2c3d8
    static s32 getEffectLevel(const ksys::act::ActorLinkConstDataAccess& accessor,
                              const sead::SafeString& effect);
    static bool hasAncientPowUp(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isClimbWaterfallEnabled(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isSpinAttackEnabled(const ksys::act::ActorLinkConstDataAccess& accessor);
    static const sead::SafeString&
    getHeadMaskType(const ksys::act::ActorLinkConstDataAccess& accessor);
    static void getAffectRotOffsetShield(const ksys::act::ActorLinkConstDataAccess& accessor,
                                         sead::Vector3f* offset);
    static void getAffectTransOffsetShield(const ksys::act::ActorLinkConstDataAccess& accessor,
                                           sead::Vector3f* offset);
    /// @return -1 if the armor cannot be dyed.
    static s32 getDyeColor(const ksys::act::ActorLinkConstDataAccess& accessor);
    // endregion

    ksys::act::Actor* m31() override { return getWearerActor(); }
    void onEnterCalcInit() override;
    void preCalc() override;
    void m70() override;
    void postCalc() override;
    int getCalcTiming() override;
    bool m86() override;
    ksys::act::Chemical* getChemicalStuff() override;
    // 0x0000007100e2a684
    void initMaterialAnim(void* arg) override;

    virtual void syncWithWearer();

    /// @return the actor that is wearing this armor.
    ksys::act::Actor* getWearerActor();
    void setWearer(ksys::act::Actor* wearer);
    void setArmors(ksys::act::PlayerArmors* armors) { mArmors = armors; }
    // 0x0000007100e2ad7c
    void bindPauseMenuPlayerModel();

    const sead::SafeString& getShiekerStoneNodeNameWithWaist() const;
    const sead::SafeString& getShiekerStoneNodeNameWithHand() const;
    bool getShiekerStoneTransOffsetWithWaist(sead::Vector3f* offset);
    /// Gets the offset that is specified by the upper armor of the wearer.
    bool getUpperArmorShiekerStoneTransOffset(sead::Vector3f* offset);
    /// @param offset Rotation in radians
    bool getShiekerStoneRotOffsetWithWaist(sead::Vector3f* offset);
    /// Gets the offset that is specified by the upper armor of the wearer.
    bool getUpperArmorShiekerStoneRotOffset(sead::Vector3f* offset);
    bool getShiekerStoneTransOffsetWithHand(sead::Vector3f* offset) const;
    /// @param offset Rotation in radians
    bool getShiekerStoneRotOffsetWithHand(sead::Vector3f* offset) const;
    bool hasUpperArmorChanged();

    void applyDyeColor(const s32& color);

protected:
    InitResult init_() override;
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void onPreDeleteStart_(PrepareArg& arg) override;

    void syncASWithWearer();
    void updateMantleMaterials();
    void updatePorchVisibility();
    bool acquireUpperArmor(ksys::act::ActorLinkConstDataAccess* accessor);
    const sead::SafeString& getUpperArmorName();
    void setBeltVisible(bool visible);

    /* 0x840 */ ksys::act::BaseProcLink mWearerLink;
    /* 0x850 */ ksys::act::PlayerArmors* mArmors = nullptr;
    /* 0x858 */ s32 mDyeColor = -1;
    /* 0x85c */ s32 mInitialDyeColor = -1;
    /* 0x860 */ bool mEnableDynamicColorChange = false;
    /* 0x861 */ bool mIsBeltVisible = false;
    /* 0x868 */ sead::CriticalSection mCS;
    /* 0x8a8 */ u8 _8a8 = 0xff;
    /* 0x8b0 */ ksys::act::BoneCopyActorBind mBoneCopyBind;
    /* 0x8f8 */ ksys::act::ModelBindInfo mModelBind;
    /* 0x998 */ sead::SafeString mUpperArmorName;
};
KSYS_CHECK_SIZE_NX150(ArmorBase, 0x9a8);

}  // namespace uking::act
