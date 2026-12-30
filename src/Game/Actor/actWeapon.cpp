#include "Game/Actor/actWeapon.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Damage/actDamageMgrWeapon.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actArmorBase.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actClothReactionUnit.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actDropData.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actNPC.h"
#include "Game/Actor/actSensorUserTag.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Event/evtEventUtil.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/Profiles/actOptionalWeapon.h"
#include "KingSystem/ActorSystem/actActorContactCollectorBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/actWeaponDropOption.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyFromShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBow.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardianMiniWeapon.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseRider.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLargeSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectMasterSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectShield.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSmallSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSpear.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWeaponCommon.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWeaponThrow.h"
#include "KingSystem/Sound/sndUtil.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::act {

WeaponModifierInfo::WeaponModifierInfo(const ui::PouchItem& item) {
    fromItem(item);
}

void WeaponModifierInfo::fromItem(const ui::PouchItem& item) {
    if (item.getType() <= ui::PouchItemType::Shield) {
        set(item.getWeaponData().mModifier, item.getWeaponData().mModifierValue);
    } else {
        flags.setDirect(0);
        value = 0;
    }
}

int WeaponModifierInfo::getAddLife() const {
    if (flags.isOff(WeaponModifier::AddLife))
        return 0;
    return getLifeMultiplier() * value;
}

int WeaponModifierInfo::getLifeMultiplier() {
    return 100;
}

void WeaponModifierInfo::loadPorchSwordFlag(int idx) {
    set(ksys::gdt::getFlag_PorchSword_FlagSp(idx), ksys::gdt::getFlag_PorchSword_ValueSp(idx));
}

void WeaponModifierInfo::loadPorchShieldFlag(int idx) {
    set(ksys::gdt::getFlag_PorchShield_FlagSp(idx), ksys::gdt::getFlag_PorchShield_ValueSp(idx));
}

void WeaponModifierInfo::loadPorchBowFlag(int idx) {
    set(ksys::gdt::getFlag_PorchBow_FlagSp(idx), ksys::gdt::getFlag_PorchBow_ValueSp(idx));
}

void WeaponModifierInfo::savePorchSwordFlag(int idx) const {
    ksys::gdt::setFlag_PorchSword_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_PorchSword_ValueSp(value, idx);
}

void WeaponModifierInfo::savePorchShieldFlag(int idx) const {
    ksys::gdt::setFlag_PorchShield_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_PorchShield_ValueSp(value, idx);
}

void WeaponModifierInfo::savePorchBowFlag(int idx) const {
    ksys::gdt::setFlag_PorchBow_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_PorchBow_ValueSp(value, idx);
}

void WeaponModifierInfo::loadEquipStandSwordFlag(int idx) {
    set(ksys::gdt::getFlag_EquipStandSword_FlagSp(idx),
        ksys::gdt::getFlag_EquipStandSword_ValueSp(idx));
}

void WeaponModifierInfo::loadEquipStandShieldFlag(int idx) {
    set(ksys::gdt::getFlag_EquipStandShield_FlagSp(idx),
        ksys::gdt::getFlag_EquipStandShield_ValueSp(idx));
}

void WeaponModifierInfo::loadEquipStandBowFlag(int idx) {
    set(ksys::gdt::getFlag_EquipStandBow_FlagSp(idx),
        ksys::gdt::getFlag_EquipStandBow_ValueSp(idx));
}

void WeaponModifierInfo::saveEquipStandSwordFlag(int idx) const {
    ksys::gdt::setFlag_EquipStandSword_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_EquipStandSword_ValueSp(value, idx);
}

void WeaponModifierInfo::saveEquipStandShieldFlag(int idx) const {
    ksys::gdt::setFlag_EquipStandShield_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_EquipStandShield_ValueSp(value, idx);
}

void WeaponModifierInfo::saveEquipStandBowFlag(int idx) const {
    ksys::gdt::setFlag_EquipStandBow_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_EquipStandBow_ValueSp(value, idx);
}

void WeaponModifierInfo::addModifierParams(ksys::act::InstParamPack& params) const {
    params->add(value, "AddParam");
    params->add(int(flags.getDirect()), "AddSpecialFlag");
}

void WeaponModifierInfo::set(u32 type_, u32 value_) {
    flags.setDirect(type_);
    value = value_;
}

bool WeaponModifierRanges::loadTierBlue(const sead::SafeString& actor) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, actor.cstr()))
        return false;

    addAtkMin = ksys::act::getWeaponCommonSharpWeaponAddAtkMin(iter);
    addAtkMax = ksys::act::getWeaponCommonSharpWeaponAddAtkMax(iter);

    addLifeMin = ksys::act::getWeaponCommonSharpWeaponAddLifeMin(iter);
    addLifeMax = ksys::act::getWeaponCommonSharpWeaponAddLifeMax(iter);

    addCrit = ksys::act::getWeaponCommonSharpWeaponAddCrit(iter);

    addGuardMin = ksys::act::getWeaponCommonSharpWeaponAddGuardMin(iter);
    addGuardMax = ksys::act::getWeaponCommonSharpWeaponAddGuardMax(iter);

    return true;
}

bool WeaponModifierRanges::loadTierYellow(const sead::SafeString& actor) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, actor.cstr()))
        return false;

    isTierYellow = true;

    addAtkMin = ksys::act::getWeaponCommonPoweredSharpAddAtkMin(iter);
    addAtkMax = ksys::act::getWeaponCommonPoweredSharpAddAtkMax(iter);

    addLifeMin = ksys::act::getWeaponCommonPoweredSharpAddLifeMin(iter);
    addLifeMax = ksys::act::getWeaponCommonPoweredSharpAddLifeMax(iter);

    addGuardMin = ksys::act::getWeaponCommonPoweredSharpWeaponAddGuardMin(iter);
    addGuardMax = ksys::act::getWeaponCommonPoweredSharpWeaponAddGuardMax(iter);

    addThrowMin = ksys::act::getWeaponCommonPoweredSharpAddThrowMin(iter);
    addThrowMax = ksys::act::getWeaponCommonPoweredSharpAddThrowMax(iter);

    addSpreadFire = ksys::act::getWeaponCommonPoweredSharpAddSpreadFire(iter);
    addZoomRapid = ksys::act::getWeaponCommonPoweredSharpAddZoomRapid(iter);

    addRapidFireMin = ksys::act::getWeaponCommonPoweredSharpAddRapidFireMin(iter);
    addRapidFireMax = ksys::act::getWeaponCommonPoweredSharpAddRapidFireMax(iter);

    addSurfMaster = ksys::act::getWeaponCommonPoweredSharpAddSurfMaster(iter);

    return true;
}

WeaponModifier WeaponModifierRanges::getRandomModifier() const {
    u32 max = 1;
    WeaponModifier modifier = WeaponModifier::None;

    if (addAtkMin > 0) {
        modifier = WeaponModifier::AddAtk;
        ++max;
    }

    if (addLifeMin > 0) {
        const u32 x = sead::GlobalRandom::instance()->getU32(max);
        if (x == 0) {
            modifier = WeaponModifier::AddLife;
            ++max;
        }
    }

    if (addCrit && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddCrit;
        ++max;
    }

    if (addGuardMin > 0 && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddGuard;
        ++max;
    }

    if ((addThrowMin != 1.0 || addThrowMax != 1.0) &&
        sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddThrow;
        ++max;
    }

    if (addSpreadFire && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddSpreadFire;
        ++max;
    }

    if (addZoomRapid && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddZoomRapid;
        ++max;
    }

    if ((addRapidFireMin != 1.0 || addRapidFireMax != 1.0) &&
        sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddRapidFire;
        ++max;
    }

    if (addSurfMaster && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddSurfMaster;
        ++max;
    }

    return modifier;
}

bool WeaponModifierRanges::isConfigValid() const {
    if (addAtkMin <= 0 && addLifeMin <= 0 && !addCrit && addGuardMin <= 0 && addThrowMin == 1.0 &&
        addThrowMax == 1.0 && !addSpreadFire && !addZoomRapid && addRapidFireMin == 1.0 &&
        addRapidFireMax == 1.0 && !addSurfMaster) {
        return false;
    }

    if (addAtkMin < 0 || (addAtkMin > 0 && addAtkMin > addAtkMax))
        return false;

    if (addLifeMin < 0 || (addLifeMin > 0 && addLifeMin > addLifeMax))
        return false;

    if (addThrowMin < 0.0 || (addThrowMin > 0.0 && addThrowMin > addThrowMax))
        return false;

    if (addRapidFireMin < 0.0 || (addRapidFireMin > 0.0 && addRapidFireMin > addRapidFireMax))
        return false;

    return true;
}

bool WeaponModifierInfo::pickRandomBlueModifierAmiibo(const sead::SafeString& actor) {
    if (!ksys::act::InfoData::instance())
        return false;

    WeaponModifierRanges ranges;
    if (!ranges.loadTierBlue(actor))
        return false;

    return pickRandomModifierAmiibo(ranges);
}

bool WeaponModifierInfo::pickRandomModifierAmiibo(const WeaponModifierRanges& ranges) {
    const auto modifier = ranges.getRandomModifier();
    switch (modifier) {
    case WeaponModifier::None:
        return false;
    case WeaponModifier::AddAtk:
        if (ranges.addAtkMax > 0)
            setModifier(WeaponModifier::AddAtk, ranges.addAtkMax);
        return true;
    case WeaponModifier::AddLife:
        if (ranges.addLifeMax > 0)
            setModifier(WeaponModifier::AddLife, ranges.addLifeMax);
        return true;
    case WeaponModifier::AddThrow:
        if (ranges.addThrowMax > 0.0)
            setModifierFloat(WeaponModifier::AddThrow, ranges.addThrowMax);
        return true;
    case WeaponModifier::AddSpreadFire:
        setModifier(WeaponModifier::AddSpreadFire, 5);
        return true;
    case WeaponModifier::AddRapidFire:
        if (ranges.addRapidFireMin > 0.0)
            setModifierFloat(WeaponModifier::AddRapidFire, ranges.addRapidFireMin);
        return true;
    case WeaponModifier::AddSurfMaster: {
        if (!ksys::act::GlobalParameter::instance())
            return true;
        auto* param = ksys::act::GlobalParameter::instance()->getGlobalParam();
        if (param && param->mShieldSurfMasterFrictionRatio.ref() > 0.0) {
            setModifierFloat(WeaponModifier::AddSurfMaster,
                             param->mShieldSurfMasterFrictionRatio.ref());
        }
        return true;
    }
    case WeaponModifier::AddGuard:
        if (ranges.addGuardMax > 0) {
            /// @bug This is supposed to be WeaponModifier::AddGuard.
            setModifier(WeaponModifier::AddLife, ranges.addGuardMax);
        }
        return true;
    default:
        flags = modifier;
        value = 0;
        return true;
    }
}

bool WeaponModifierInfo::pickRandomYellowModifierAmiibo(const sead::SafeString& actor) {
    if (!ksys::act::InfoData::instance())
        return false;

    WeaponModifierRanges ranges;
    if (!ranges.loadTierYellow(actor))
        return false;

    return pickRandomModifierAmiibo(ranges);
}

// NON_MATCHING: isConfigValid() somehow does not match when inlined (but matches the Wii U version)
bool WeaponModifierInfo::pickRandomBlueModifierTbox(const sead::SafeString& actor) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, actor.cstr()))
        return false;

    WeaponModifierRanges ranges;
    if (!ranges.loadTierBlue(actor))
        return false;

    if (!ranges.isConfigValid())
        return false;

    return pickRandomModifier(ranges);
}

bool WeaponModifierInfo::pickRandomModifier(const WeaponModifierRanges& ranges) {
    const auto modifier = ranges.getRandomModifier();
    if (modifier == WeaponModifier::None)
        return false;

    if (ranges.isTierYellow)
        flags.set(WeaponModifier::IsYellow);

    switch (modifier) {
    case WeaponModifier::AddAtk: {
        const auto min = ranges.addAtkMin;
        const auto max = ranges.addAtkMax;
        const auto val = sead::GlobalRandom::instance()->getS32Range(min, max + 1);
        if (val > 0)
            setModifier(WeaponModifier::AddAtk, val);
        return true;
    }
    case WeaponModifier::AddLife: {
        const auto min = ranges.addLifeMin;
        const auto max = ranges.addLifeMax;
        const auto val = sead::GlobalRandom::instance()->getS32Range(min, max + 1);
        if (val > 0)
            setModifier(WeaponModifier::AddLife, val);
        return true;
    }
    case WeaponModifier::AddThrow: {
        const auto val =
            sead::GlobalRandom::instance()->getF32Range(ranges.addThrowMin, ranges.addThrowMax);
        if (val > 0)
            setModifierFloat(WeaponModifier::AddThrow, val);
        return true;
    }
    case WeaponModifier::AddSpreadFire:
        setModifier(WeaponModifier::AddSpreadFire, 5);
        return true;
    case WeaponModifier::AddRapidFire: {
        const auto val = sead::GlobalRandom::instance()->getF32Range(ranges.addRapidFireMin,
                                                                     ranges.addRapidFireMax);
        if (val > 0)
            setModifierFloat(WeaponModifier::AddRapidFire, val);
        return true;
    }
    case WeaponModifier::AddSurfMaster: {
        if (!ksys::act::GlobalParameter::instance())
            return true;
        auto* param = ksys::act::GlobalParameter::instance()->getGlobalParam();
        if (param && param->mShieldSurfMasterFrictionRatio.ref() > 0.0) {
            setModifierFloat(WeaponModifier::AddSurfMaster,
                             param->mShieldSurfMasterFrictionRatio.ref());
        }
        return true;
    }
    case WeaponModifier::AddGuard: {
        const auto min = ranges.addGuardMin;
        const auto max = ranges.addGuardMax;
        const auto val = sead::GlobalRandom::instance()->getS32Range(min, max + 1);
        if (val > 0)
            setModifier(WeaponModifier::AddGuard, val);
        return true;
    }
    default:
        flags = modifier;
        value = 0;
        return true;
    }
}

bool WeaponModifierRanges::loadTierBlue(const ksys::res::GParamList& gparamlist) {
    const auto* param = gparamlist.getWeaponCommon();
    addAtkMin = param->mSharpWeaponAddAtkMin.ref();
    addAtkMax = param->mSharpWeaponAddAtkMax.ref();
    addLifeMin = param->mSharpWeaponAddLifeMin.ref();
    addLifeMax = param->mSharpWeaponAddLifeMax.ref();
    addCrit = param->mSharpWeaponAddCrit.ref();
    addGuardMin = param->mSharpWeaponAddGuardMin.ref();
    addGuardMax = param->mSharpWeaponAddGuardMax.ref();
    return true;
}

// NON_MATCHING: isConfigValid() somehow does not match when inlined (but matches the Wii U version)
bool WeaponModifierInfo::pickRandomBlueModifierActor(
    const ksys::act::ActorLinkConstDataAccess& acc) {
    WeaponModifierRanges ranges;
    const auto& gparamlist = *acc.getGParamList();
    if (ranges.loadTierBlue(gparamlist)) {
        static_cast<void>(acc.getName());
        if (ranges.isConfigValid())
            return pickRandomModifier(ranges);
    }
    return false;
}

// NON_MATCHING: isConfigValid() somehow does not match when inlined (but matches the Wii U version)
bool WeaponModifierInfo::pickRandomYellowModifierTbox(const sead::SafeString& actor) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, actor.cstr()))
        return false;

    WeaponModifierRanges ranges;
    if (!ranges.loadTierYellow(actor))
        return false;

    if (!ranges.isConfigValid())
        return false;

    return pickRandomModifier(ranges);
}

bool WeaponModifierRanges::loadTierYellow(const ksys::res::GParamList& gparamlist) {
    const auto* param = gparamlist.getWeaponCommon();
    isTierYellow = true;
    addAtkMin = param->mPoweredSharpAddAtkMin.ref();
    addAtkMax = param->mPoweredSharpAddAtkMax.ref();
    addLifeMin = param->mPoweredSharpAddLifeMin.ref();
    addLifeMax = param->mPoweredSharpAddLifeMax.ref();
    addGuardMin = param->mPoweredSharpWeaponAddGuardMin.ref();
    addGuardMax = param->mPoweredSharpWeaponAddGuardMax.ref();
    addThrowMin = param->mPoweredSharpAddThrowMin.ref();
    addThrowMax = param->mPoweredSharpAddThrowMax.ref();
    addSpreadFire = param->mPoweredSharpAddSpreadFire.ref();
    addZoomRapid = param->mPoweredSharpAddZoomRapid.ref();
    addRapidFireMin = param->mPoweredSharpAddRapidFireMin.ref();
    addRapidFireMax = param->mPoweredSharpAddRapidFireMax.ref();
    addSurfMaster = param->mPoweredSharpAddSurfMaster.ref();
    return true;
}

// NON_MATCHING: isConfigValid() somehow does not match when inlined (but matches the Wii U version)
bool WeaponModifierInfo::pickRandomYellowModifierActor(
    const ksys::act::ActorLinkConstDataAccess& acc) {
    WeaponModifierRanges ranges;
    const auto& gparamlist = *acc.getGParamList();
    if (ranges.loadTierYellow(gparamlist)) {
        static_cast<void>(acc.getName());
        if (ranges.isConfigValid())
            return pickRandomModifier(ranges);
    }
    return false;
}

static ui::PouchItemType getPouchItemTypeFromSlot(s32 slot) {
    switch (slot % 3) {
    case 0:
        return ui::PouchItemType::Sword;
    case 1:
        return ui::PouchItemType::Shield;
    case 2:
        return ui::PouchItemType::Bow;
    default:
        return ui::PouchItemType::Invalid;
    }
}

Weapon::Weapon(const CreateArg& arg)
    : WeaponBase(arg), _d5c(mScale), mAtk(this),
      mEmitBlinkEffectDelegate(this, &Weapon::invokedEmitBlinkEffect), _f78(this) {}

Weapon::~Weapon() = default;

void Weapon::removePhysicsBodyIfBroken() {
    if (hasParentActor())
        getMainBody();

    const s32* life = getLife();
    if (!life || *life > 0)
        return;

    if (mThrowRigidBody && mThrowRigidBody->isAddedToWorld())
        mThrowRigidBody->removeFromWorld();
}

void Weapon::breakIfNeeded() {
    if (!mFlags.isOn(8)) {
        if (!mParentLink.hasProc() && !mWeaponFlags.isOn(2 | 0x10)) {
            if (sead::DynamicCast<DamageMgr>(getDamageMgr()))
                calcDamage(this);
            else
                updateLifeMaybe(nullptr);
        } else {
            const s32* life = getLife();
            if ((!life || *life >= 1) && mDamageMgr)
                updateLifeMaybe(nullptr);
        }

        const s32* life = getLife();
        if (life && *life <= 0)
            mWeaponFlags.set(0x200);
    }

    auto* damage_mgr = sead::DynamicCast<DamageMgrWeapon>(getDamageMgr());
    if (!damage_mgr || !mWeaponFlags.isOn(0x200))
        return;

    if (mDamageMgr && mDamageMgr->getField50() == 9 && mDamageMgr->getField54() == 30) {
        getDieInfo()->mType = DieInfo::Type(4);
    } else {
        ksys::xlink::xlinkSearchAndEmit(this, "Break", ksys::xlink::LinkType::Both, nullptr);
        getDieInfo()->mType = DieInfo::Type(2);
    }

    if (mDropData)
        mDropData->setFlagsFromDamage(getDamageMgr(), false);
    killWithDropsAndEffects(0);
    if (isParentPlayer())
        onBreak();
}

void Weapon::onBreak() {
    if (isParentPlayer() && !_fc8 && !mRequest.data.is_porch_drop && !isPickUpRequestedMaybe()) {
        if (isMasterSword()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mParentLink, &accessor);
            auto* recover_time = const_cast<s32*>(
                &getParam()->getRes().mGParamList->getMasterSword()->mRecoverTime.ref());
            sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x800007c),
                        recover_time, false);
            masterSwordBroken();
        } else {
            weaponBroken(this);
        }
    }

    addTgtRigidBodiesToWorld(this);
    if (!hasCanPullGiantObjectTag())
        setTgtBodyContactLayerSensorQueryOnly(this);

    if (auto* physics = mPhysics) {
        physics->setFlag20000(false);
        if (auto* bodies = physics->findRigidBodySet(getStr_Tgt()))
            bodies->setTransform(mMtx);
    }

    if (mClothReactionUnit)
        mClothReactionUnit->activate();
}

bool Weapon::willBreakOnNextAttack() {
    if (sead::DynamicCast<PlayerBase>(getParentActor())) {
        if (auto* damage_mgr = sead::DynamicCast<DamageMgrWeapon>(getDamageMgr())) {
            const s32* life = getLife();
            if ((life ? *life : 1) <= damage_mgr->getLifeDamage())
                return true;
        }
    }
    return false;
}

void Weapon::resetAtkBodies(bool x) {
    if (isPlayerControlled())
        return;

    mWeaponFlags.reset(2);
    initAtkBodies(x);

    if (isParentPlayer()) {
        if (mCurrentAtkBody != mPlayerAtkBodyMaybe) {
            if (mCurrentAtkBody)
                removeAttackRigidBodyFromWorld(mCurrentAtkBody);
            mCurrentAtkBody = mPlayerAtkBodyMaybe;
            setAttackSensorTargetMaskFFFD(getActorAttackSensor(this));
        }
    } else if (isParentNpc()) {
        if (mCurrentAtkBody != mNpcAtkBodyMaybe) {
            if (mCurrentAtkBody)
                removeAttackRigidBodyFromWorld(mCurrentAtkBody);
            mCurrentAtkBody = mNpcAtkBodyMaybe;
            setAttackSensorTargetMask8(getActorAttackSensor(this));
        }
    } else {
        if (mCurrentAtkBody != mAtkBodyMaybe) {
            if (mCurrentAtkBody)
                removeAttackRigidBodyFromWorld(mCurrentAtkBody);
            mCurrentAtkBody = mAtkBodyMaybe;
            setAttackSensorTargetMask15(getActorAttackSensor(this));
        }
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mParentLink, &accessor);
    copyActorAtkField20FromActor(&accessor, this);
    if (mCurrentAtkBody) {
        mCurrentAtkBody->setTransform(mMtx, ksys::phys::PropagateToLinkedMotions(true));
        addAttackRigidBodyToWorld(mCurrentAtkBody, nullptr);
        setBodyContactLayerSensorNoHit(mCurrentAtkBody, nullptr);
    }
}

bool Weapon::isIgnitable() {
    auto* chemical = getChemicalStuff();
    return chemical && chemical->isIgnitable();
}

bool Weapon::isElectrifiable() {
    auto* chemical = getChemicalStuff();
    return chemical && chemical->isElectrifiable();
}

void Weapon::sendGetWeaponMsgToParentPlayer() {
    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(mRequest.data.parent_link.getProc(nullptr, nullptr));
    if (!actor || !ksys::act::isPlayerProfile(actor))
        return;

    if (isMeleeWeapon())
        sendMessage(*actor->getMesTransceiverId(), ksys::MessageType(0x8000013), nullptr, true);
    else if (isShield())
        sendMessage(*actor->getMesTransceiverId(), ksys::MessageType(0x8000014), nullptr, true);
    else if (isBow())
        sendMessage(*actor->getMesTransceiverId(), ksys::MessageType(0x8000015), nullptr, true);
}

bool Weapon::isParentPlayerFlagMaybe() {
    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(mRequest.data.parent_link.getProc(nullptr, nullptr));
    if (!actor || !ksys::act::isPlayerProfile(actor))
        return false;
    auto* player = sead::DynamicCast<PlayerBase>(actor);
    return player && player->isFlag2000000Maybe();
}

f32 Weapon::getWeaponLength() {
    if (hasCanPullGiantObjectTag() && mCurrentAtkBody) {
        sead::BoundBox3f aabb;
        mCurrentAtkBody->getAabbInLocal(&aabb);
        return aabb.getSizeY();
    }
    return getParam()->getRes().mGParamList->getAttack()->mRange.ref() * _d5c.z;
}

f32 Weapon::getJustAvoidAcceptRange(bool is_player) {
    if (!hasCanPullGiantObjectTag()) {
        const auto* global = ksys::act::GlobalParameter::instance();
        const auto* params = global ? global->getGlobalParam() : nullptr;
        if (params) {
            f32 scale = _d5c.z;
            if (is_player)
                scale = 1.0f;
            switch (mType) {
            case WeaponType::SmallSword:
                return params->mJustAvoidAcceptWpRangeSS.ref() * scale;
            case WeaponType::LargeSword:
                return params->mJustAvoidAcceptWpRangeLS.ref() * scale;
            case WeaponType::Spear:
                return params->mJustAvoidAcceptWpRangeSP.ref() * scale;
            default:
                if (is_player)
                    return getParam()->getRes().mGParamList->getAttack()->mRange.ref();
                break;
            }
        }
    }
    return getWeaponLength();
}

void Weapon::updateNoStrikeLightningFromParent() {
    auto* chemical = getChemicalStuff();
    if (!chemical)
        return;

    chemical->setElectricityDisabledMaybe(false);
    if (mParentLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mParentLink, &accessor);
        if (accessor.hasTag(0xf97d1393))
            chemical->setElectricityDisabledMaybe(true);
    }
}

void Weapon::applyPendingChemicalState() {
    if (!mChemicalRequest.requested)
        return;

    if (auto* chemical = getChemicalStuff()) {
        switch (mChemicalRequest.data) {
        case 2:
            chemical->sub_7100D8EEE0();
            break;
        case 0:
            chemical->resetVoltageMaybe();
            break;
        case 3:
            if (isIgnitable()) {
                if (auto* self_chemical = getChemicalStuff())
                    self_chemical->ignite(0, 2, 0, true, 0);
            }
            break;
        }
    }
    mChemicalRequest.requested = false;
}

void Weapon::doAttackMaybe() {
    if (auto* chemical = getChemicalStuff()) {
        if (sub_710067477C())
            chemical->sub_7100D90E40(false);
        else
            chemical->sub_7100D90E40(true);
    }

    if (!mCurrentAtkBody)
        return;

    doAttackMaybe_inner0();
    doAttackMaybe_inner1();
    if (mCurrentAtkBody &&
        int(mCurrentAtkBody->getContactLayer()) != ksys::phys::ContactLayer::SensorNoHit)
        cutGrassOnAttack();
}

void Weapon::addMainBodyToWorld() {
    auto* body = getMainBody();
    if (!body)
        return;

    body->setTransform(mMtx, ksys::phys::PropagateToLinkedMotions(true));
    body->enableContactLayer(ksys::phys::ContactLayer(5));
    if (!hasCanPullGiantObjectTag())
        body->updateCollidableQualityType(false);
    if (!body->isAddedToWorld())
        body->addToWorld();
    if (mPhysics)
        mPhysics->addNavMeshCutsMaybe(nullptr);
}

s32 Weapon::getGlobalWeaponRickeyLife() {
    const auto* global = ksys::act::GlobalParameter::instance();
    if (!global)
        return 0;
    const auto* params = global->getGlobalParam();
    return params ? params->mWeaponRickeyLife.ref() * 100 : 0;
}

ksys::act::IDamageManager* Weapon::getDamageMgr() {
    return mDamageMgr;
}

void Weapon::onEnterCalcInit() {
    WeaponBase::onEnterCalcInit();

    if (mNoDrawTimerMaybe >= 0)
        _4f8 = mNoDrawTimerMaybe;

    if (mMagneComponent)
        mMagneComponent->init(this);

    if (mClothReactionUnit) {
        mClothReactionUnit->resetBones();
        _fe8 = false;
    }

    if (!mWeaponFlags.isOn(2) && !hasCanPullGiantObjectTag())
        setTgtBodyContactLayerSensorQueryOnly(this);

    mRepairReceiver.reset();
    _f78.reset();

    if (mModifierInfo.flags.getDirect() != 0) {
        if (auto* client = ksys::act::getAttClientByName(this, "NoticeDo"))
            client->setAppealCallback(&mEmitBlinkEffectDelegate);
    }

    mWeaponFlags2.makeAllZero();
    _e58 = sead::SafeString::cEmptyString;
    _e68 = sead::SafeString::cEmptyString;
    _fc8 = false;
    _102c = 0.12f;
}

void Weapon::UnkF78::reset() {
    _10 = true;
    _8 = 0;
    _c = 0;
    _11 = true;
    if (!weapon)
        return;

    auto* as_list = weapon->getASList();
    if (!as_list)
        return;

    if (weapon->isHeldMaybe()) {
        if (as_list->hasAnimationMaybe("Off")) {
            _10 = false;
            as_list->startAnimationMaybe(-1.0f, -1.0f, "Off", 0, 0, true);
        }
    } else if (!weapon->isHeldMaybe()) {
        if (as_list->hasAnimationMaybe("On")) {
            as_list->startAnimationMaybe(-1.0f, -1.0f, "On", 0, 0, true);
            const f32 frame = as_list->callPlayer(0, 0, &ksys::as::ASPlayer::getFrameCountMaybe);
            as_list->callPlayer(0, 0, &ksys::as::ASPlayer::setFrameMaybe, frame);
        }
    }
}

void Weapon::updateMtxFromPhysics() {
    if (!mThrowRigidBody || !mThrowRigidBody->isAddedToWorld()) {
        Actor::updateMtxFromPhysics();
        return;
    }

    sead::Vector3f velocity;
    mThrowRigidBody->getRigidBodyAccessor().getLinearVelocity(&velocity);
    velocity = velocity * (1.0f / 30.0f);
    sead::Vector3f ang_velocity;
    mThrowRigidBody->getRigidBodyAccessor().getAngularVelocity(&ang_velocity);
    ang_velocity = ang_velocity * (1.0f / 30.0f);
    mVelocity = velocity;
    mAngVelocity = ang_velocity;
    mMtx = mThrowRigidBody->getTransform();
    nullsub_4648();
}

bool Weapon::handleActorMessage(const ksys::Message* message) {
    if (mMagneComponent && mMagneComponent->handleActorMessage(message))
        return true;

    if (message->getType() == ksys::MessageType(0x3000007))
        return hasParentActor();

    if (message->getType() == ksys::MessageType(0x800002c)) {
        if (auto* chemical = getChemicalStuff())
            chemical->sub_7100D90B78();
        return true;
    }

    if (mRepairReceiver.receive(*message))
        return true;

    if (_eb0.receive(*message)) {
        if (isShield() && !isHeldMaybe()) {
            mIsFireGuarding = true;
            return true;
        }
        return false;
    }

    if (mHitNoDamageReceiver.receive(*message))
        return true;

    if (mArrowHitShieldReceiver.receive(*message))
        return true;

    return false;
}

ksys::act::Actor* Weapon::getArrowActor() {
    if (isBow() && (mArrowStateMaybe == 1 || mArrowStateMaybe == 2))
        return sead::DynamicCast<ksys::act::Actor>(getConnectedCalcChild());
    return nullptr;
}

void Weapon::setModelColor(const sead::Color4f& color) {
    if (mModelColor == color)
        return;

    if (mModel)
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(mModel, color);

    auto* arrow = getArrowActor();
    if (arrow && arrow->getModel())
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(arrow->getModel(), color);

    mModelColor = color;
}

void Weapon::setModelOpacityWithArrow(f32 opacity) {
    if (mModel)
        setModelOpacity(opacity);

    auto* arrow = getArrowActor();
    if (arrow && arrow->getModel())
        arrow->setModelOpacity(opacity);
}

void Weapon::setModelOpacityImmediate(f32 opacity) {
    if (mModel) {
        setModelOpacity(opacity);
        applyModelOpacity();
    }

    auto* optional_weapon = getOptionalWeapon();
    if (optional_weapon && optional_weapon->getModel()) {
        optional_weapon->setModelOpacity(opacity);
        optional_weapon->applyModelOpacity();
    }

    auto* arrow = getArrowActor();
    if (arrow && arrow->getModel()) {
        arrow->setModelOpacity(opacity);
        arrow->applyModelOpacity();
    }
}

void Weapon::setModelIceRatio(f32 ratio) {
    if (mModelIceRatio == ratio)
        return;

    if (mModel)
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setChemicalIceRatio(mModel, ratio);

    auto* arrow = getArrowActor();
    if (arrow && arrow->getModel()) {
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setChemicalIceRatio(arrow->getModel(),
                                                                               ratio);
    }

    if (auto* physics = mPhysics) {
        if (ratio == 0.0f)
            physics->setFlag20000(false);
        else
            physics->setFlag20000(true);
    }
    mModelIceRatio = ratio;
}

void Weapon::setWarpEffectValueWithArrow(f32 value) {
    if (mModel)
        setWarpEffectValueMaybe(value);

    auto* arrow = getArrowActor();
    if (arrow && arrow->getModel())
        arrow->setWarpEffectValueMaybe(value);
}

void Weapon::applyOpacityFadeRequest() {
    if (!mModel || !mOpacityFadeRequest.requested)
        return;

    if (mOpacityFadeRequest.data.immediate) {
        if (auto* parent = sead::DynamicCast<ksys::act::Actor>(getParentActor()))
            setModelOpacityWithArrow(parent->m139());
        return;
    }

    const f32 speed = mOpacityFadeRequest.data.opacity;
    const f32 opacity = sead::Mathf::clamp(speed + m139(), 0.0f, 1.0f);
    if (sead::Mathf::equalsEpsilon(opacity, 0.0f))
        mActorFlags2.set(ActorFlag2::_20);
    setModelOpacityWithArrow(opacity);
    mOpacityFadeRequest.requested = false;

    if (mXLink) {
        if (speed < 0.0f)
            mXLink->sleep(1);
        else
            mXLink->toggle(1);
    }
}

bool Weapon::getPlayerAttentionTargetEnemyMaybe(ksys::act::BaseProcLink* target) {
    if (!isParentPlayer())
        return false;

    ksys::act::BaseProcLink link;
    if (ksys::act::Attention::instance()->getLockOnTarget(&link) &&
        ksys::act::isEnemyProfile(&link) && mActionRequest.data._20.hasProc()) {
        if (mActionRequest.data._20 == link) {
            *target = link;
            return true;
        }
        if (ksys::act::isEnemyProfile(&mActionRequest.data._20)) {
            *target = mActionRequest.data._20;
            return true;
        }
    }
    return false;
}

void Weapon::launchElectricWaterBallAtHitTarget(ksys::act::Actor* attacker) {
    if (!mBulletHandle || !hasChemicalEnergyForUse() || !uking::act::hasAttackInfo(this))
        return;

    auto* info = uking::act::getAttackInfo(this, 0);
    if (!info)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->target, &accessor);
    if (ksys::act::isEnemyProfile(&info->target) || ksys::act::isPreyOrSwarm(&info->target) ||
        ksys::act::isHorseProfile(&info->target)) {
        if (!(accessor.getChemicalObjectWetRatio(0) > 0.1f))
            return;
    } else if (ksys::act::isNPCProfile(&info->target) || !accessor.isChemicalConductive(0)) {
        return;
    }

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    sead::Vector3f pos;
    accessor.getActorMtx().getTranslation(pos);
    pos.y = info->pos.y;
    mtx.setTranslation(pos);
    launchPreparedBullet(&mBulletHandle->handle, this, mtx, attacker);
}

void Weapon::updateLifeMaybe(ksys::act::Actor* attacker) {
    if (mDamageMgr->getField54() == -1)
        return;

    if ((isThrowingBreakWeapon() && mWeaponFlags.isOn(2)) || mWeaponFlags.isOn(0x10)) {
        if (auto* damage_mgr = sead::DynamicCast<DamageMgrWeapon>(mDamageMgr))
            damage_mgr->setOwnedByPlayer(false);
    }

    const s32* life = getLife();
    const f32 old_life = life ? *life : 1.0f;
    const bool damaged = mDamageMgr->applyDamage(*static_cast<Actor*>(this)->getLife());
    life = getLife();
    const s32 new_life = life ? *life : 1;

    if ((mPlayerAtkBodyMaybe && mCurrentAtkBody == mPlayerAtkBodyMaybe && mWeaponFlags.isOn(2)) ||
        mWeaponFlags.isOn(0x10) || isParentPlayer()) {
        if (!isParentPlayer() || !isUnequipRequested()) {
            const f32 rickey_life = getGlobalWeaponRickeyLife();
            if (new_life <= 0) {
                if (isMasterSword())
                    ui::showInfoOverlayWithString(13, getName().cstr());
                else
                    ui::showInfoOverlayWithString(9, getName().cstr());
            } else if (old_life > rickey_life && new_life <= rickey_life) {
                if (isMasterSword())
                    ui::showInfoOverlayWithString(12, getName().cstr());
                else
                    ui::showInfoOverlayWithString(8, getName().cstr());
            }
        }
    }

    if (damaged && !(isParentPlayer() && isUnequipRequested()) && isParentPlayer()) {
        const auto type = getPouchItemTypeFromSlot(mSlot);
        auto* mgr = ui::PauseMenuDataMgr::instance();
        life = getLife();
        mgr->setEquippedWeaponItemValue(life ? *life : 1, type);
    }

    launchElectricWaterBallAtHitTarget(attacker);
}

bool Weapon::getMainBodyMaterialMask(ksys::phys::MaterialMask* mask) {
    auto* body = getMainBody();
    if (!body)
        return false;
    auto* shape_body = sead::DynamicCast<ksys::phys::RigidBodyFromShape>(body);
    if (!shape_body)
        return false;
    *mask = *shape_body->tryGetMaterialMask();
    return true;
}

void Weapon::getEquipRotOffset(sead::Vector3f* offset) {
    if (isHeldMaybe() || !ksys::act::hasTag(&mParentLink, 0xbc723f22)) {
        WeaponBase::getEquipRotOffset(offset);
        return;
    }

    if (isSmallSword())
        *offset = getParam()->getRes().mGParamList->getSmallSword()->mStandEquipRotOffset.ref();
    else if (isLargeSword())
        *offset = getParam()->getRes().mGParamList->getLargeSword()->mStandEquipRotOffset.ref();
    else if (isSpear())
        *offset = getParam()->getRes().mGParamList->getSpear()->mStandEquipRotOffset.ref();
    else if (isShield())
        *offset = getParam()->getRes().mGParamList->getShield()->mStandEquipRotOffset.ref();
    else if (isBow())
        *offset = getParam()->getRes().mGParamList->getBow()->mStandEquipRotOffset.ref();
    else
        *offset = sead::Vector3f::zero;
}

void Weapon::getEquipTransOffset(sead::Vector3f* offset) {
    if (isHeldMaybe() || !ksys::act::hasTag(&mParentLink, 0xbc723f22)) {
        WeaponBase::getEquipTransOffset(offset);
        return;
    }

    if (isSmallSword())
        *offset = getParam()->getRes().mGParamList->getSmallSword()->mStandEquipTransOffset.ref();
    else if (isLargeSword())
        *offset = getParam()->getRes().mGParamList->getLargeSword()->mStandEquipTransOffset.ref();
    else if (isSpear())
        *offset = getParam()->getRes().mGParamList->getSpear()->mStandEquipTransOffset.ref();
    else if (isShield())
        *offset = getParam()->getRes().mGParamList->getShield()->mStandEquipTransOffset.ref();
    else if (isBow())
        *offset = getParam()->getRes().mGParamList->getBow()->mStandEquipTransOffset.ref();
    else
        *offset = sead::Vector3f::zero;
}

void Weapon::getHoldRotOffset(sead::Vector3f* offset) {
    if (!ksys::act::hasTag(&mParentLink, 0xbc723f22)) {
        WeaponBase::getHoldRotOffset(offset);
        return;
    }

    if (isSmallSword())
        *offset = getParam()->getRes().mGParamList->getSmallSword()->mPlayerHoldRotOffset.ref();
    else if (isLargeSword())
        *offset = getParam()->getRes().mGParamList->getLargeSword()->mPlayerHoldRotOffset.ref();
    else if (isSpear())
        *offset = getParam()->getRes().mGParamList->getSpear()->mPlayerHoldRotOffset.ref();
    else if (isShield())
        *offset = getParam()->getRes().mGParamList->getShield()->mPlayerHoldRotOffset.ref();
    else if (isBow())
        *offset = getParam()->getRes().mGParamList->getBow()->mPlayerHoldRotOffset.ref();
    else
        *offset = sead::Vector3f::zero;
}

void Weapon::getHoldTransOffset(sead::Vector3f* offset) {
    if (!ksys::act::hasTag(&mParentLink, 0xbc723f22)) {
        WeaponBase::getHoldTransOffset(offset);
        return;
    }

    if (isSmallSword())
        *offset = getParam()->getRes().mGParamList->getSmallSword()->mPlayerHoldTransOffset.ref();
    else if (isLargeSword())
        *offset = getParam()->getRes().mGParamList->getLargeSword()->mPlayerHoldTransOffset.ref();
    else if (isSpear())
        *offset = getParam()->getRes().mGParamList->getSpear()->mPlayerHoldTransOffset.ref();
    else if (isShield())
        *offset = getParam()->getRes().mGParamList->getShield()->mPlayerHoldTransOffset.ref();
    else if (isBow())
        *offset = getParam()->getRes().mGParamList->getBow()->mPlayerHoldTransOffset.ref();
    else
        *offset = sead::Vector3f::zero;
}

void Weapon::updateScaleForBoundNpcOrEnemy() {
    if (hasParentActor())
        return;
    if (!get1a0() &&
        !(mMapObject && mMapObject->getFlags0().isOn(ksys::map::Object::Flag0::_20000)))
        return;
    if (!mModelBindInfo)
        return;

    auto* actor = mModelBindInfo->getActor(this);
    if (!actor)
        return;

    if (ksys::act::isNPCProfile(actor)) {
        sead::Vector3f scale = _d5c;
        scale *= getNpcEquipmentScale(actor, _9f8);
        mScale = scale;
    } else if (ksys::act::isEnemyProfile(actor)) {
        sead::Vector3f scale = _d5c;
        scale *= getParam()->getRes().mGParamList->getWeaponCommon()->mEnemyEqScale.ref();
        scale *= getEnemyRaceWeaponScaleByType(actor, getType());
        mScale = scale;
    }
}

void Weapon::postCalc() {
    if (_f73)
        return;

    WeaponBase::postCalc();
    mWeaponFlags.change(4, isHeldMaybe());
    switch (mActionRequest.data.type) {
    case 3:
        mArrowStateMaybe = 1;
        break;
    case 4:
        mArrowStateMaybe = 2;
        break;
    case 5:
        mArrowStateMaybe = 0;
        break;
    default:
        if (mActionRequest.data.isShotMaybe())
            mArrowStateMaybe = 0;
        break;
    }

    mWeaponFlags2.reset(1);
    if (mMagneComponent)
        mMagneComponent->calcMagneGrab();
    if (mClothReactionUnit && !hasParentActor() && mClothReactionUnit)
        mClothReactionUnit->calcGroundUnits();
    syncModelStateFromParent();
    updateScaleForBoundNpcOrEnemy();
}

void Weapon::preDelete2_(const PreDeleteArg& arg) {
    if (mDropData) {
        DropData::destroy(mDropData);
        mDropData = nullptr;
    }

    mAtk.free();

    delete mMagneComponent;
    mMagneComponent = nullptr;

    if (mContactCollector) {
        mContactCollector->free();
        if (mContactCollector)
            delete mContactCollector;
        mContactCollector = nullptr;
    }

    if (auto* damage_mgr = mDamageMgr) {
        damage_mgr->freeCallbacks();
        damage_mgr->preDelete1();
        damage_mgr->preDelete2();
        if (mDamageMgr)
            delete mDamageMgr;
        mDamageMgr = nullptr;
    }

    if (mClothReactionUnit) {
        delete mClothReactionUnit;
        mClothReactionUnit = nullptr;
    }

    if (mBulletHandle) {
        delete mBulletHandle;
        mBulletHandle = nullptr;
    }

    if (mChemicalEnergy) {
        delete mChemicalEnergy;
        mChemicalEnergy = nullptr;
    }

    if (mThrowRigidBody) {
        if (mThrowRigidBody->isAddedToWorld())
            mThrowRigidBody->removeFromWorldImmediately();
        if (mPhysics) {
            mPhysics->deleteRigidBody(mThrowRigidBody);
            mThrowRigidBody = nullptr;
        }
    }
}

void Weapon::invokedEmitBlinkEffect(ksys::act::Actor*) {
    ksys::act::ActorLinkConstDataAccess accessor(this);
    if (!mMapObject || !ksys::act::hasForSaleLink(mMapObject))
        emitItemKirakira(true, accessor.getPreviousPos2());
}

void getActorBodyTipInLocal(ksys::act::Actor* actor, sead::Vector3f* tip) {
    auto* body = actor->getMainBody();
    if (auto* capsule = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(body)) {
        sead::Vector3f a, b;
        capsule->getVertices(&a, &b);
        *tip = sead::Vector3f(b);
    } else {
        sead::BoundBox3f aabb;
        body->getAabbInLocal(&aabb);
        const auto center = aabb.getCenter();
        tip->set(center.x, center.y, aabb.getMax().z);
    }
}

bool Weapon::x_2(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    auto* chemical = weapon->getChemicalStuff();
    return chemical && chemical->isConductiveMaybe() && !chemical->sub_7100D91080();
}

bool Weapon::x_3(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon || !weapon->mWeaponFlags.isOn(0x200))
        return false;
    auto* damage_mgr = sead::DynamicCast<DamageMgrWeapon>(weapon->getDamageMgr());
    return damage_mgr ? damage_mgr->m53() : false;
}

s32 Weapon::getArrowDeletePercent() {
    const auto* param = getParam()->getRes().mGParamList->getBow();
    if (param->mIsLeadShot.ref() || isBowMultiShot() || param->mIsRapidFire.ref() ||
        isBowRapidFire()) {
        return 100;
    }

    if (isParentPlayer())
        return 0;

    if (auto* enemy = sead::DynamicCast<Enemy>(getParentActor())) {
        sead::FixedSafeString<32> arrow_name;
        if (enemy->getArrowName(&arrow_name)) {
            const s32 shoot_num = ksys::act::getArrowEnemyShootNumForDelete(
                ksys::act::InfoData::instance(), arrow_name.cstr());
            if (shoot_num < 1)
                return 0;
            if (enemy->getNumArrowsShotMaybe() >= shoot_num)
                return 100;
            return ksys::act::getArrowArrowDeletePer(ksys::act::InfoData::instance(),
                                                     arrow_name.cstr());
        }
    }
    return 0;
}

s32 Weapon::getEffectiveAttackPower(ksys::act::Actor* actor) {
    s32 power = getAttackPower();

    if (auto* player = sead::DynamicCast<PlayerBase>(actor ? actor : getParentActor())) {
        const f32 ancient_rate = player->getAncientAttackRate();
        if (!sead::Mathf::equalsEpsilon(ancient_rate, 1.0f) &&
            ksys::act::hasTag(this, ksys::act::tags::AncientWeapon)) {
            power = power * ancient_rate;
        }

        const f32 bone_rate = player->getBoneAttackRate();
        if (!sead::Mathf::equalsEpsilon(bone_rate, 1.0f) &&
            ksys::act::hasTag(this, ksys::act::tags::BoneWeapon)) {
            power = power * bone_rate;
        }

        power *= player->getAtkMultiplier();
    }

    auto* combat_actor = sead::DynamicCast<CombatActor>(actor);
    if (!combat_actor)
        combat_actor = sead::DynamicCast<CombatActor>(getParentActor());
    if (combat_actor)
        power += combat_actor->getBaseAtkPower();
    return power;
}

void Weapon::setAttackSensorParams(u32 flags, AttackDirType dir, const sead::BitFlag8* x, s32 a4,
                                   s32 a5, f32 power, f32 scale) {
    if (!mCurrentAtkBody)
        return;

    if (!sead::Mathf::equalsEpsilon(scale, mCurrentAtkBody->getScale())) {
        if (scale <= 0.0f)
            scale = 1.0f;
        mCurrentAtkBody->setScale(scale);
    }

    u32 attack_flags = getFlags(flags);
    const auto* param = getParam()->getRes().mGParamList->getAttack();
    const bool is_weak = (attack_flags & 6) == 0;
    const s32& impulse_small = param->mImpulse.ref();
    const s32& impulse_large = param->mImpulseLarge.ref();
    s32 impulse = f32(is_weak ? impulse_small : impulse_large);
    s32 impact = param->mGuardBreakPower.ref();
    impact = is_weak ? impact : (impact * 3) >> 1;

    if (x && x->isOn(4))
        impulse = a5;
    isParentPlayer();
    if (x && x->isOn(1))
        impact = -1;
    const s32 power_int = power;
    const s32 type = getSensorAttackType();
    if (x && x->isOn(2))
        attack_flags |= mModifierInfo.flags.isOn(WeaponModifier::AddCrit) ? 0x20000 : 0;

    getActorAttackSensor(this)->setAttackParams(type, attack_flags, power_int, impulse, 0.0f,
                                                impact, 1, s32(dir), false, a4, -1);
}

inline bool Weapon::isChemicalObjectActiveMaybe() {
    if (!mChemical)
        return false;
    const auto* body = std::as_const(*mChemical).getBody(0);
    return body && body->isRigidAttribute6Or14Set();
}

u32 Weapon::getFlags(const u32& flags) {
    u32 result = flags;
    auto* chemical = getChemicalStuff();
    if ((chemical && chemical->getC0() == 2) ||
        (isChemicalObjectActiveMaybe() && hasChemicalEnergyForUse())) {
        result |= 0x200;
    }

    chemical = getChemicalStuff();
    if (chemical && chemical->getC0() == 1)
        result |= 0x400;

    if (const auto* param = getParam()->getRes().mGParamList->getWeaponCommon()) {
        result = param->mIsHammer.ref() ? result | 0x1000 : result;
        result = param->mIsLuckyWeapon.ref() ? result | 0x2000 : result;
        result = param->mIsBlunt.ref() ? result | 0x4000 : result;
    }

    if (ksys::act::hasTag(this, ksys::act::tags::CanPullOutGiantObject))
        result |= 0x8000;
    return result;
}

void Weapon::doAttackMaybe_inner1() {
    if (!getParentActor())
        return;

    if (mAttackRequest.requested) {
        const auto& request = mAttackRequest.data;
        if (request.type == 0 || request.type == 2) {
            _d08 = true;
            _cf4 = request.attack_flags;
            _d00 = request._c;
            _d04 = request._8;
            _cf8 = request.dir;
            _d0c = request._18;
            _d10 = request._1c;
            _cfc = request._14;
            _d09 = request.type == 2;
            _d14 = request._24;
            if (!request._28) {
                resetAttackRigidBodyContactLayer(mCurrentAtkBody, this,
                                                 getParentActor()->getPhysics()->getGroupHandler(
                                                     ksys::phys::ContactLayerType::Sensor));
            }
        } else if (m184()) {
            _d08 = false;
            _d09 = false;
            _cf4 = 0;
            _cf8 = AttackDirType::Invalid;
            _cfc = 0;
            _d00 = 1.0f;
            _d0c = 1;
            _d10 = 1;
            _d14 = 1;
            setBodyContactLayerSensorNoHit(mCurrentAtkBody,
                                           getParentActor()->getPhysics()->getGroupHandler(
                                               ksys::phys::ContactLayerType::Sensor));
        }
        mAttackRequest.requested = false;
    }

    if (_d08) {
        s32 flags = _cf4;
        if (willBreakOnNextAttack())
            flags |= 0x120000;
        const f32 power = getEffectiveAttackPower(nullptr) * _d04;
        const f32 scale = _d00 * mScale.x;
        setAttackSensorParams(flags, getAttackDirTypeMaybe(), &_cfc, _d0c, _d10, power, scale);
        mWeaponFlags.set(8);
    } else {
        if (mCurrentAtkBody)
            mCurrentAtkBody->setScale(mScale.x);
        if (mWeaponFlags.isOn(8))
            mWeaponFlags.set(0x400);
        mWeaponFlags.reset(8);
    }
}

void Weapon::prepareDrop(const sead::Vector3f& velocity, bool a2, bool a3,
                         ksys::act::WeaponDropOption* option, bool a5) {
    if (auto* opt = sead::DynamicCast<ksys::act::WeaponDropOption>(option)) {
        using Flag = ksys::act::WeaponDropOption::Flag;
        if (opt->flags.isOn(Flag::KeepParentLink))
            _f60.operator=(mParentLink);
        _f70 = opt->flags.isOn(Flag::_2);
        _f71 = opt->flags.isOn(Flag::_4);
    } else {
        _f70 = false;
        _f71 = false;
    }

    if (_598)
        _598->_26.set(1);

    auto* weapon = getOptionalWeapon();
    if (weapon && weapon->getModel()) {
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(
            weapon->getModel(), sead::Color4f{0, 0, 0, 0});
        weapon->setModelOpacity(1.0f);
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setChemicalIceRatio(weapon->getModel(),
                                                                               0.0f);
        weapon->setWarpEffectValueMaybe(0.0f);
        weapon->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_20);
    }
}

void Weapon::detachFromParent() {
    _598->_26.reset(1);

    if (isParentPlayer())
        weaponBroken(this);

    removeTgtRigidBodiesFromWorld(this);
    if (!hasCanPullGiantObjectTag())
        setTgtBodyContactLayerSensorQueryOnly(this);

    if (mCurrentAtkBody) {
        removeAttackRigidBodyFromWorld(mCurrentAtkBody);
        mCurrentAtkBody = nullptr;
    }
    mWeaponFlags.set(0x10);

    if (auto* chemical = getChemicalStuff()) {
        if (!isChemicalFlag2Set(chemical))
            addChemicalToWorld(chemical);
        chemical->getFlagsC().reset(0x18000);
        if (u32(mType) <= u32(WeaponType::Shield)) {
            if (auto* weapon_chemical = getChemicalStuff()) {
                if (isShield())
                    weapon_chemical->getFlagsC().reset(0x1000);
                else if (isMeleeWeapon())
                    weapon_chemical->getFlagsC().reset(0x800);
                else if (isBow())
                    weapon_chemical->getFlagsC().reset(0x2000);
            }
        }
    }

    if (mModel) {
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(
            mModel, sead::Color4f{0, 0, 0, 0});
        setModelOpacity(1.0f);
        setWarpEffectValueMaybe(0.0f);
        mModelColor = {0, 0, 0, 0};
    }

    if (isBow()) {
        auto* arrow = sead::DynamicCast<ksys::act::Actor>(getConnectedCalcChild());
        if (arrow && arrow->getModel()) {
            ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(
                arrow->getModel(), sead::Color4f{0, 0, 0, 0});
            arrow->setModelOpacity(1.0f);
            arrow->setWarpEffectValueMaybe(0.0f);
        }
    }

    _fc9 = false;
    WeaponBase::detachFromParent();
}

inline void Weapon::syncChemicalStateFromParent(ksys::act::Chemical* parent_chemical) {
    if (!parent_chemical)
        return;

    setModelIceRatio(parent_chemical->getIceRatioMaybe());
    if (parent_chemical->getC0() != 1)
        return;

    if (auto* chemical = getChemicalStuff()) {
        if (chemical->getC0() == 2)
            chemical->sub_7100D8EEE0();
        chemical->setIgniteDisabledMaybe(true);
    }
    if (mXLink)
        mXLink->setFlag800();
}

void Weapon::syncModelStateFromParent() {
    if (!hasParentActor())
        return;

    if (isParentPlayer()) {
        auto* parent = getParentActor();
        if (!parent)
            return;
        if (auto* player = sead::DynamicCast<PlayerBase>(parent)) {
            setModelColor(player->getDamageColor());
            setModelOpacityWithArrow(player->m139());
            setWarpEffectValueWithArrow(player->getWarpEffectValue());
        }
        syncChemicalStateFromParent(parent->getChemicalStuff());
    } else if (m142()) {
        auto* parent = getParentActor();
        if (!parent)
            return;
        setWarpEffectValueWithArrow(parent->getWarpEffectValueMaybe());
        syncChemicalStateFromParent(parent->getChemicalStuff());
        setModelOpacityWithArrow(parent->m139());
    } else if (isParentNpc()) {
        if (mOpacityFadeRequest.requested)
            applyOpacityFadeRequest();
    }
}

void Weapon::setDamage(s32 damage) {
    if (auto* damage_mgr = sead::DynamicCast<DamageMgrWeapon>(mDamageMgr)) {
        Struct20 data;
        data.mField_8 = damage_mgr->getLifeDamage() * damage;
        data.mField_14 = 5;
        data.mField_18 = 15;
        damage_mgr->combineStruct20(&data);
    } else if (auto* base_mgr = sead::DynamicCast<DamageManagerBase>(mDamageMgr)) {
        Struct20 data;
        data.mField_8 = damage;
        data.mField_14 = 5;
        data.mField_18 = 15;
        base_mgr->combineStruct20(&data);
    }
}

void Weapon::setThrowVelocity(const sead::Vector3f& velocity) {
    if (mThrowRigidBody) {
        if (isParentPlayer()) {
            sead::Vector3f dir;
            dir.set(velocity);
            dir.normalize();
            const auto* gparam = getParam()->getRes().mGParamList;
            if (gparam && gparam->getWeaponThrow())
                dir *= calcThrowDistance(dir);
            mThrowRigidBody->setLinearVelocity(dir * 30.0f);
        } else {
            mThrowRigidBody->setLinearVelocity(velocity * 30.0f);
        }
    } else if (auto* body = getMainBody()) {
        body->setLinearVelocity(velocity * 30.0f);
    }
}

f32 Weapon::calcThrowDistance(const sead::Vector3f& dir) {
    const auto* gparam = getParam()->getRes().mGParamList;
    if (!gparam || !gparam->getWeaponThrow())
        return 0.0f;

    if (!isSpear()) {
        return getParam()->getRes().mGParamList->getWeaponThrow()->mThrowSpeed.ref() *
               mModifierInfo.getThrowRate();
    }

    if (auto* body = getMainBody()) {
        sead::Vector3f start;
        sead::Vector3f end;
        sead::BoundBox3f aabb;
        body->getAabbInLocal(&aabb);
        const sead::Vector3f center = aabb.getCenter();
        const sead::Vector3f front{center.x, center.y, aabb.getMax().z};
        const sead::Vector3f offset = dir * (front - center).length();

        body->getAabbInWorld(&aabb);
        start = offset + aabb.getCenter();
        end = dir * 2.0f + start;

        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.setStartAndEnd(start, end);
        query.enableLayer(ksys::phys::ContactLayer::EntityGround);
        query.enableLayer(ksys::phys::ContactLayer(10));
        query.enableLayer(ksys::phys::ContactLayer(2));
        query.enableLayer(ksys::phys::ContactLayer(12));
        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            sead::Vector3f hit_pos;
            query.getHitPosition(&hit_pos);
            return (hit_pos - start).length() * 0.5f;
        }
    }
    return getParam()->getRes().mGParamList->getWeaponThrow()->mThrowSpeed.ref() *
           mModifierInfo.getThrowRate();
}

bool Weapon::hasChemicalEnergyForUse() {
    if (!mChemicalEnergy)
        return true;
    if (mChemicalEnergy->isEmpty())
        return false;
    return mChemicalEnergy->hasEnoughForUse();
}

void WeaponChemicalEnergy::update(Weapon* weapon) {
    mFlags.reset(8);
    const f32 max = getMax();

    if (weapon) {
        auto* parent = weapon->getParentActor();
        auto* chemical = parent ? parent->getChemicalStuff() : nullptr;
        if (chemical && chemical->getC0() == 1)
            return;
    }

    if (mFlags.isOn(4)) {
        mFlags.reset(4);
        mRecoverTimer = mParam->mChemicalEnergyRecoverInterval.ref();
    }

    if (mFlags.isOn(2 | 0x10))
        return;

    if (mRecoverTimer > 0.0f)
        ksys::Timer::update(&mRecoverTimer, -1.0f);

    if (mRecoverTimer <= 0.0f) {
        const s32 max_energy = max;
        mEnergy +=
            mParam->mChemicalEnergyRecoverRate.ref() * ksys::VFR::instance()->getDeltaFrame();
        mFlags.set(8);
        if (mEnergy >= max_energy) {
            mEnergy = max_energy;
            mFlags.reset(1 | 8);
        }
        mRecoverTimer = 0.0f;
    }
}

f32 WeaponChemicalEnergy::getAmountUsed() const {
    if (mWeapon && mWeapon->isSpear() && mWeapon->getAttackRequest()._14.isOn(8)) {
        f32 amount = 0.0f;
        if (const auto* energy = mWeapon->getChemicalEnergy())
            amount = s32(energy->getMax()) / 13;
        return s32(mEnergy / amount) == 1 ? mEnergy : amount;
    }
    return mParam->mChemicalEnergyAmountUsed.ref();
}

bool WeaponChemicalEnergy::hasEnoughForUse() const {
    return mEnergy >= getAmountUsed();
}

f32 WeaponChemicalEnergy::getMax() const {
    return mParam->mChemicalEnergyMax.ref();
}

void WeaponChemicalEnergy::consumeOnUse() {
    consume(getAmountUsed());
}

void WeaponChemicalEnergy::consume(f32 amount) {
    mEnergy -= amount;
    if (mEnergy <= 0.0f) {
        mEnergy = 0.0f;
        mFlags.set(1);
    }
}

void WeaponChemicalEnergy::consumeAll() {
    consume(getMax());
}

void Weapon::notifyPlayerWeaponBroken() {
    weaponBroken(this);
    _fc8 = true;
}

void Weapon::onPickedUp(bool play_sound) {
    const auto& name = getName();
    ksys::act::callGetDemoHandler(this, name);
    ui::openPickUpScreen(this);
    if (play_sound)
        ksys::snd::emitActorGetDemoSound(name);
    cancelEquipRequestMaybe();
    emitDeadUpLifeZeroAndSetRevival();
    unlinkPlacementObj();
    resetMubinBymlIter();
    ksys::act::disableAllAttClients(this);
}

bool Weapon::isUnequipping() {
    if (isUnequipRequested())
        return true;
    if (!isParentPlayer())
        return false;
    auto* parent = getParentActor();
    if (!parent || !parent->getASList())
        return false;
    return parent->getASList()->checkEvent(0x3f, nullptr, 2, 0,
                                           &ksys::as::ASPlayer::checkTriggerEvent, true);
}

bool Weapon::m196(sead::SafeString* name) {
    if (!name)
        return false;
    if (getParam()->getRes().mGParamList->getWeaponCommon())
        return !name->isEmpty();
    *name = sead::SafeString::cEmptyString;
    return false;
}

bool Weapon::m239() {
    if (!isParentPlayer())
        return false;
    auto* player = sead::DynamicCast<PlayerBase>(getParentActor());
    if (!player || player->getWeaponType() != 1)
        return false;
    return player->getWeapons()->getSlot(0).is_holstered;
}

void Weapon::calcPorchDropMtx(sead::Matrix34f* mtx, ksys::act::Actor* actor) {
    dropActorFromPorchCalculateMtx(mtx, actor);
}

void Weapon::updateLifeAndSetBrokenFlag(ksys::act::Actor* attacker) {
    updateLifeMaybe(attacker);
    const s32* life = static_cast<Actor*>(this)->getLife();
    if (life && *life <= 0)
        mWeaponFlags.set(0x200);
}

void Weapon::masterSwordReturnToForest() {
    ui::showInfoOverlayWithString(0x21, getName().cstr());
    ksys::xlink::xlinkSearchAndEmit(this, "Return", ksys::xlink::LinkType(2), nullptr);
    deleteLater(DeleteReason::_0);
}

bool Weapon::getArrowCount(s32* count) {
    if (auto* parent = sead::DynamicCast<CombatActor>(getParentActor())) {
        const bool has_nocked_arrow = hasNockedArrow();
        sead::FixedSafeString<32> name;
        if (parent->getArrowName(&name)) {
            *count = ui::getPorchNum(name);
            if (*count <= 0)
                goto no_arrows;
            *count = sead::Mathi::max(*count - has_nocked_arrow, 0);
            return true;
        }
    }

no_arrows:
    *count = 0;
    return false;
}

void Weapon::addParentHorseRiderWeaponTransOffsetMaybe(sead::Vector3f* offset) {
    auto* parent = sead::DynamicCast<CombatActor>(getParentActor());
    if (!parent || !parent->usesHorseRiderParams()) {
        *offset = sead::Vector3f::zero;
        return;
    }
    sead::Vector3f rider_offset;
    if (isSmallSword())
        rider_offset = parent->getParam()
                           ->getRes()
                           .mGParamList->getHorseRider()
                           ->mWeaponTransOffsetSmallSword.ref();
    else if (isLargeSword())
        rider_offset = parent->getParam()
                           ->getRes()
                           .mGParamList->getHorseRider()
                           ->mWeaponTransOffsetLargeSword.ref();
    else if (isSpear())
        rider_offset = parent->getParam()
                           ->getRes()
                           .mGParamList->getHorseRider()
                           ->mWeaponTransOffsetSpear.ref();
    else if (isShield())
        rider_offset = parent->getParam()
                           ->getRes()
                           .mGParamList->getHorseRider()
                           ->mWeaponTransOffsetShield.ref();
    else if (isBow())
        rider_offset =
            parent->getParam()->getRes().mGParamList->getHorseRider()->mWeaponTransOffsetBow.ref();
    else
        rider_offset = sead::Vector3f::zero;
    *offset += rider_offset;
}

bool Weapon::isTrueFormMasterSword() {
    if (isMasterSword() && DamageInfoMgr::instance() &&
        DamageInfoMgr::instance()->isTrueFormMasterSword()) {
        return true;
    }
    return false;
}

bool Weapon::isArrowLoadingOrNocked() {
    if (mWeaponFlags.isOn(0x80))
        return true;
    return isBow() && getConnectedCalcChild() != nullptr;
}

s32 Weapon::getMaxLife() {
    const bool can_pull = hasCanPullGiantObjectTag();
    const s32 life = WeaponBase::getMaxLife();
    if (can_pull)
        return life;
    return (mModifierInfo.getAddLifeValue() + life) * WeaponModifierInfo::getLifeMultiplier();
}

ksys::act::IDropData* Weapon::getDropData() {
    return mDropData;
}

bool Weapon::requestEquip(s32 slot, ksys::act::Actor* actor, const char* hold_node,
                          const char* equip_node, bool x, bool y) {
    if (!WeaponBase::requestEquip(slot, actor, hold_node, equip_node, x, y))
        return false;
    if (_598)
        _598->_26.set(1);
    _f60.reset();
    return true;
}

bool Weapon::requestUnequip() {
    if (!WeaponBase::requestUnequip())
        return false;
    if (_598)
        _598->_26.set(1);
    _f60.reset();
    return true;
}

bool Weapon::requestDrop(const sead::Vector3f& velocity, bool a2, bool a3,
                         ksys::act::WeaponDropOption* option, bool a5) {
    prepareDrop(velocity, false, false, option, false);
    return WeaponBase::requestDrop(velocity, a2, a3, option, a5);
}

bool Weapon::requestDropAtPos(const sead::Vector3f& pos, const sead::Vector3f& velocity, bool a3,
                              bool a4, ksys::act::WeaponDropOption* option, bool a6) {
    prepareDrop(pos, false, false, option, false);
    return WeaponBase::requestDropAtPos(pos, velocity, a3, a4, option, a6);
}

bool Weapon::requestPorchDrop(const sead::Vector3f& pos, void* a2) {
    if (_598)
        _598->_26.set(1);
    return WeaponBase::requestPorchDrop(pos, a2);
}

bool Weapon::requestThrowWithRawVelocity(const sead::Vector3f& velocity) {
    if (_598)
        _598->_26.set(1);
    return WeaponBase::requestThrowWithRawVelocity(velocity);
}

bool Weapon::isHeldMaybe() {
    if (isDropRequested())
        return mWeaponFlags.isOn(4);
    if (!getParentActor())
        return false;
    auto* weapons = getParentActorWeapons();
    if (!weapons)
        return false;
    if (u32(mSlot) < 6)
        return weapons->getSlot(mSlot).is_holstered;
    return false;
}

bool Weapon::isParentPlayerGrabHoldMaybe() {
    if (!isParentPlayer())
        return false;
    auto* player = sead::DynamicCast<PlayerBase>(getParentActor());
    if (!player || player->isGrabPouchUpperASActive())
        return false;
    if (player->_d11)
        return true;
    return player->isParagliderOut();
}

bool Weapon::isParentPlayerSquatting() {
    if (!isParentPlayer())
        return false;
    auto* player = sead::DynamicCast<PlayerBase>(getParentActor());
    if (!player)
        return false;
    if (player->isSquatting())
        return true;
    return player->_cec.isOn(0x10);
}

bool Weapon::isParentGuardianMini() {
    auto* parent = getParentActor();
    return parent && ksys::act::hasTag(parent, ksys::act::tags::TeamGuardianMini);
}

bool Weapon::getBindMyNodeName(sead::SafeString* name) {
    if (!name)
        return false;

    auto* parent = getParentActor();
    if (parent && ksys::act::hasTag(parent, ksys::act::tags::TeamGuardianMini)) {
        if (const auto* param = getParam()->getRes().mGParamList->getGuardianMiniWeapon()) {
            *name = param->mBindMyNodeName.ref();
            return !name->isEmpty();
        }
    }
    *name = sead::SafeString::cEmptyString;
    return false;
}

bool Weapon::isThrowingBreakWeapon() {
    const auto* param = getParam()->getRes().mGParamList->getWeaponCommon();
    return param && param->mIsThrowingBreakWeapon.ref();
}

bool Weapon::isBurning() {
    auto* chemical = getChemicalStuff();
    if (!chemical)
        return false;
    return chemical->getC0() == 2;
}

f32 Weapon::m139() {
    if ((isParentPlayer() || m142()) && _4f0 < 1.0f)
        return _4f0;
    return Actor::m139();
}

bool Weapon::bowHasArrowName() {
    const auto* param = getParam()->getRes().mGParamList->getBow();
    if (param && !param->mArrowName.ref().isEmpty())
        return true;
    return false;
}

bool Weapon::isMagicFireObj() {
    return ksys::act::hasTag(this, ksys::act::tags::MagicFireObj);
}

bool Weapon::isBowMultiShot() {
    if (getParam()->getRes().mGParamList->getBow()->mIsLeadShot.ref())
        return true;
    return mModifierInfo.flags.isOn(WeaponModifier::AddSpreadFire) && mModifierInfo.value > 0;
}

s32 Weapon::getBowLeadShotNum() {
    if (mModifierInfo.flags.isOn(WeaponModifier::AddSpreadFire) && mModifierInfo.value > 0)
        return static_cast<s32>(static_cast<f32>(mModifierInfo.value));
    return getParam()->getRes().mGParamList->getBow()->mLeadShotNum.ref();
}

bool Weapon::isBowRapidFire() {
    if (getParam()->getRes().mGParamList->getBow()->mIsRapidFire.ref())
        return true;
    return mModifierInfo.flags.isOn(WeaponModifier::AddZoomRapid);
}

s32 Weapon::getBowRapidFireNum() {
    if (mModifierInfo.flags.isOn(WeaponModifier::AddZoomRapid))
        return 3;
    return getParam()->getRes().mGParamList->getBow()->mRapidFireNum.ref();
}

bool Weapon::isZoomRapidBow() {
    if (getParam()->getRes().mGParamList->getBow()->mIsLongRange.ref())
        return true;
    return mModifierInfo.flags.isOn(WeaponModifier::AddZoomRapid);
}

f32 Weapon::getBowExtraDamageRatio() {
    return getParam()->getRes().mGParamList->getBow()->mExtraDamageRatio.ref();
}

f32 Weapon::getBowBaseAttackPowerRatio() {
    return getParam()->getRes().mGParamList->getBow()->mBaseAttackPowerRatio.ref();
}

bool Weapon::isOnGround() {
    return act::isBgGroundHit(this, false) || act::hasSteepContact(this, false) ||
           act::hasBodyHitsForActor(this, false);
}

bool Weapon::isBgGroundHit() {
    return act::isBgGroundHit(this, false);
}

bool Weapon::isPlayerControlled() {
    return mActorFlags2.isOn(ActorFlag2::_200);
}

bool Weapon::isMeleeWeapon() const {
    return isSmallSword() || isLargeSword() || isSpear();
}

bool Weapon::isSmallSword() const {
    return mType == WeaponType::SmallSword;
}

bool Weapon::isLargeSword() const {
    return mType == WeaponType::LargeSword;
}

bool Weapon::isSpear() const {
    return mType == WeaponType::Spear;
}

bool Weapon::isShield() const {
    return mType == WeaponType::Shield;
}

bool Weapon::isBow() const {
    return mType == WeaponType::Bow;
}

bool Weapon::isBoomerang() const {
    const auto* param = getParam()->getRes().mGParamList->getWeaponCommon();
    return param && param->mIsBoomerang.ref();
}

void Weapon::getParentWeaponAffectRotOffsetShield(sead::Vector3f* offset) {
    if (isParentPlayer() || ksys::act::sub_7100EFD8E4(getParentActor())) {
        if (auto* parent = sead::DynamicCast<CombatActor>(getParentActor())) {
            ksys::act::ActorLinkConstDataAccess weapon;
            auto& link = parent->getWeapons()->getSlot(0).link;
            if (link.hasProc())
                ksys::act::acquireActor(&link, &weapon);
            ksys::act::sub_7100EFA114(weapon, offset);
            return;
        }
    }
    *offset = sead::Vector3f::zero;
}

void Weapon::getParentWeaponAffectTransOffsetShield(sead::Vector3f* offset) {
    if (isParentPlayer() || ksys::act::sub_7100EFD8E4(getParentActor())) {
        if (auto* parent = sead::DynamicCast<CombatActor>(getParentActor())) {
            ksys::act::ActorLinkConstDataAccess weapon;
            auto& link = parent->getWeapons()->getSlot(0).link;
            if (link.hasProc())
                ksys::act::acquireActor(&link, &weapon);
            ksys::act::sub_7100EFA23C(weapon, offset);
            return;
        }
    }
    *offset = sead::Vector3f::zero;
}

void Weapon::getParentWeaponAffectRotOffsetBow(sead::Vector3f* offset) {
    if (isParentPlayer() || ksys::act::sub_7100EFD8E4(getParentActor())) {
        if (auto* parent = sead::DynamicCast<CombatActor>(getParentActor())) {
            ksys::act::ActorLinkConstDataAccess weapon;
            auto& link = parent->getWeapons()->getSlot(0).link;
            if (link.hasProc())
                ksys::act::acquireActor(&link, &weapon);
            ksys::act::sub_7100EFA364(weapon, offset);
            return;
        }
    }
    *offset = sead::Vector3f::zero;
}

void Weapon::getParentWeaponAffectTransOffsetBow(sead::Vector3f* offset) {
    if (isParentPlayer() || ksys::act::sub_7100EFD8E4(getParentActor())) {
        if (auto* parent = sead::DynamicCast<CombatActor>(getParentActor())) {
            ksys::act::ActorLinkConstDataAccess weapon;
            auto& link = parent->getWeapons()->getSlot(0).link;
            if (link.hasProc())
                ksys::act::acquireActor(&link, &weapon);
            ksys::act::sub_7100EFA48C(weapon, offset);
            return;
        }
    }
    *offset = sead::Vector3f::zero;
}

void Weapon::getSquatPlayerHoldTransAddOffset(sead::Vector3f* offset) {
    if (isParentPlayerSquatting()) {
        if (isSmallSword()) {
            *offset = getParam()
                          ->getRes()
                          .mGParamList->getSmallSword()
                          ->mSquatPlayerHoldTransAddOffset.ref();
            return;
        }
        if (isLargeSword()) {
            *offset = getParam()
                          ->getRes()
                          .mGParamList->getLargeSword()
                          ->mSquatPlayerHoldTransAddOffset.ref();
            return;
        }
        if (isSpear()) {
            *offset =
                getParam()->getRes().mGParamList->getSpear()->mSquatPlayerHoldTransAddOffset.ref();
            return;
        }
        if (isShield()) {
            *offset =
                getParam()->getRes().mGParamList->getShield()->mSquatPlayerHoldTransAddOffset.ref();
            return;
        }
        if (isBow()) {
            *offset =
                getParam()->getRes().mGParamList->getBow()->mSquatPlayerHoldTransAddOffset.ref();
            return;
        }
    }
    *offset = sead::Vector3f::zero;
}

void Weapon::getSquatPlayerHoldRotAddOffset(sead::Vector3f* offset) {
    if (isParentPlayerSquatting()) {
        if (isSmallSword()) {
            *offset = getParam()
                          ->getRes()
                          .mGParamList->getSmallSword()
                          ->mSquatPlayerHoldRotAddOffset.ref();
            return;
        }
        if (isLargeSword()) {
            *offset = getParam()
                          ->getRes()
                          .mGParamList->getLargeSword()
                          ->mSquatPlayerHoldRotAddOffset.ref();
            return;
        }
        if (isSpear()) {
            *offset =
                getParam()->getRes().mGParamList->getSpear()->mSquatPlayerHoldRotAddOffset.ref();
            return;
        }
        if (isShield()) {
            *offset =
                getParam()->getRes().mGParamList->getShield()->mSquatPlayerHoldRotAddOffset.ref();
            return;
        }
        if (isBow()) {
            *offset =
                getParam()->getRes().mGParamList->getBow()->mSquatPlayerHoldRotAddOffset.ref();
            return;
        }
    }
    *offset = sead::Vector3f::zero;
}

void Weapon::getParentArmorAffectTransOffsetShield(sead::Vector3f* offset) {
    if (auto* player = sead::DynamicCast<PlayerBase>(getParentActor())) {
        ksys::act::ActorLinkConstDataAccess armor;
        player->acquireArmorActor(&armor, 1);
        if (armor.hasProc()) {
            ArmorBase::getAffectTransOffsetShield(armor, offset);
            return;
        }
    }
    *offset = sead::Vector3f::zero;
}

void Weapon::getParentArmorAffectRotOffsetShield(sead::Vector3f* offset) {
    if (auto* player = sead::DynamicCast<PlayerBase>(getParentActor())) {
        ksys::act::ActorLinkConstDataAccess armor;
        player->acquireArmorActor(&armor, 1);
        if (armor.hasProc()) {
            ArmorBase::getAffectRotOffsetShield(armor, offset);
            return;
        }
    }
    *offset = sead::Vector3f::zero;
}

f32 Weapon::getSensorPower(const sead::BitFlag8& flags) {
    const auto* param = getParam()->getRes().mGParamList->getAttack();
    const s32& impulse = param->mImpulse.ref();
    const s32& impulse_large = param->mImpulseLarge.ref();
    return flags.isOff(6) ? impulse : impulse_large;
}

// NON_MATCHING: the flags are loaded after the parameter pointer is selected
s32 Weapon::getSensorImpact(const sead::BitFlag8& flags) {
    const s32 power = getParam()->getRes().mGParamList->getAttack()->mGuardBreakPower.ref();
    return flags.isOff(6) ? power : (power * 3) >> 1;
}

s32 Weapon::getSensorAttackType() {
    switch (mType) {
    case WeaponType::SmallSword:
        return 1;
    case WeaponType::LargeSword:
        return 2;
    case WeaponType::Spear:
        return 4;
    default:
        return 1;
    }
}

void Weapon::setWakeUpState() {
    _fb0 = 1;
}

bool Weapon::isShieldStowedOnPlayer() {
    return isShield() && isParentPlayer() && !isHeldMaybe();
}

bool Weapon::getParentPlayerEquipNodeName(sead::SafeString* name) {
    if (!name)
        return false;

    if (mSlot >= 0) {
        if (auto* player = sead::DynamicCast<PlayerBase>(getParentActor())) {
            *name = player->getEquipNodeNameMaybe(mSlot);
            return !name->isEmpty();
        }
    }
    *name = sead::SafeString::cEmptyString;
    return false;
}

bool Weapon::isMasterSword() {
    const auto* param = getParam()->getRes().mGParamList->getMasterSword();
    return param && param->mIsMasterSword.ref();
}

void Weapon::getScale(sead::Vector3f* scale) {
    *scale = _d5c;
    *scale *= getParam()->getRes().mGParamList->getWeaponCommon()->mEnemyEqScale.ref();
    *scale *= getEnemyRaceWeaponScaleByType(getParentActor(), getType());
}

f32 Weapon::getShieldSurfingFriction() {
    f32 friction = getParam()->getRes().mGParamList->getShield()->mSurfingFriction.ref();
    if (mModifierInfo.flags.isOn(WeaponModifier::AddSurfMaster))
        friction *= mModifierInfo.value / 1000.0f;
    return friction;
}

bool Weapon::shouldUnload(void* x) {
    if (ksys::StageInfo::sIsCDungeon)
        return false;
    if (hasParentActor() || mRequest.data.type != RequestType::None || mRequest.data._e1) {
        if (!_fc9)
            return false;
    } else if (_f60.hasProc()) {
        return false;
    }
    return shouldUnloadBecauseOfDistance(x);
}

void Weapon::onEnterDelete_() {
    if (mClothReactionUnit)
        mClothReactionUnit->unbindBoneHandles();
    WeaponBase::onEnterDelete_();
}

s32 Weapon::getAttackPower() {
    s32 power;
    if (isMasterSword()) {
        if (isTrueFormMasterSword()) {
            power = getParam()->getRes().mGParamList->getMasterSword()->mTrueFormAttackPower.ref();
            if (power <= 0)
                power = getParam()->getRes().mGParamList->getAttack()->mPower.ref() +
                        ksys::gdt::getFlag_MasterSword_Add_Power();
        } else {
            power = getParam()->getRes().mGParamList->getAttack()->mPower.ref() +
                    ksys::gdt::getFlag_MasterSword_Add_Power();
        }
    } else {
        power = getParam()->getRes().mGParamList->getAttack()->mPower.ref();
    }
    return power + mModifierInfo.getAddAtk();
}

s32 Weapon::getShieldGuardPower() {
    return getParam()->getRes().mGParamList->getWeaponCommon()->mGuardPower.ref() +
           mModifierInfo.getAddGuard();
}

bool Weapon::isThrowingWeapon() {
    const auto* param = getParam()->getRes().mGParamList->getWeaponCommon();
    return param && param->mIsThrowingWeapon.ref();
}

f32 Weapon::getThrowDistWithModifier() {
    return getParam()->getRes().mGParamList->getWeaponThrow()->mThrowDist.ref() *
           mModifierInfo.getThrowRate();
}

bool Weapon::isActiveEventDemo000To002() {
    return event::isActiveEventDemo000Or001Or002();
}

bool Weapon::isMasterSwordWithHolderAtFullLife() {
    if (!isMasterSword())
        return false;
    ksys::act::ActorLinkConstDataAccess holder;
    ksys::act::acquireActor(&mParentLink, &holder);
    return holder.actorGetLife() >= holder.actorGetMaxLife();
}

f32 Weapon::getMasterSwordHolderLifeClamped() {
    if (!isMasterSword())
        return 0.0f;
    ksys::act::ActorLinkConstDataAccess holder;
    ksys::act::acquireActor(&mParentLink, &holder);
    return sead::Mathf::clampMin(holder.actorGetLife(), 4.0f);
}

bool Weapon::hasHoldOffsetChanged() {
    return mWeaponFlags2.isOn(1);
}

void Weapon::setActionRequest(const WeaponActionRequest& request) {
    const auto lock = sead::makeScopedLock(mActionRequest.cs);
    mActionRequest.data = request;
    mActionRequest.requested = true;
}

void Weapon::setAttackRequest(const WeaponAttackRequest& request) {
    const auto lock = sead::makeScopedLock(mAttackRequest.cs);
    mAttackRequest.data = request;
    mAttackRequest.requested = true;
}

void Weapon::setChemicalRequest(const s32& request) {
    const auto lock = sead::makeScopedLock(mChemicalRequest.cs);
    mChemicalRequest.data = request;
    mChemicalRequest.requested = true;
}

void Weapon::setMimicMaterialRequest(const MimicMaterialRequest& request) {
    const auto lock = sead::makeScopedLock(mMimicMaterialRequest.cs);
    mMimicMaterialRequest.data = request;
    mMimicMaterialRequest.requested = true;
}

void Weapon::setStateRequestMaybe(const s32& state) {
    const auto lock = sead::makeScopedLock(mStateRequest.cs);
    mStateRequest.data = state;
    mStateRequest.requested = true;
}

void Weapon::requestOpacityFade(const OpacityFadeRequest& request) {
    const auto lock = sead::makeScopedLock(mOpacityFadeRequest.cs);
    mOpacityFadeRequest.data = request;
    mOpacityFadeRequest.requested = true;
}

bool Weapon::hasAttackInfoMaybe() {
    return act::hasAttackInfo(this);
}

bool Weapon::isGuardMaybe() {
    if (!act::hasAttackInfo(this))
        return false;
    return act::getAttackInfo(this, 0)->flags & 1;
}

bool Weapon::isGuardJustMaybe() {
    if (!act::hasAttackInfo(this))
        return false;
    return act::getAttackInfo(this, 0)->flags & 2;
}

bool Weapon::hasArrowToShoot() {
    if (!isParentPlayer() || isNotPlayerBowOrHasArrowName())
        return true;
    sead::FixedSafeString<64> name;
    if (!getArrowName(&name))
        return false;
    return ui::getPorchNum(name) > 0;
}

bool Weapon::isNotPlayerBowOrHasArrowName() {
    if (!isParentPlayer())
        return true;
    const auto* param = getParam()->getRes().mGParamList->getBow();
    if (!param)
        return false;
    return !param->mArrowName.ref().isEmpty();
}

bool Weapon::getArrowName(sead::BufferedSafeString* name) {
    const auto* param = getParam()->getRes().mGParamList->getBow();
    if (!param)
        return false;

    if (param->mArrowName.ref().isEmpty()) {
        if (auto* parent = sead::DynamicCast<CombatActor>(getParentActor()))
            return parent->getArrowName(name);
        return false;
    }
    name->copy(param->mArrowName.ref());
    return true;
}

bool Weapon::hasNockedArrow() {
    if (mActionRequest.data.isShotMaybe())
        return false;
    auto* child = sead::DynamicCast<ksys::act::Actor>(getConnectedCalcChild());
    if (!child)
        return false;
    auto* link = child->getParam()->getRes().mActorLink;
    return link && link->hasTag(ksys::act::tags::Arrow);
}

const sead::Vector3f& Weapon::getAttackDirMaybe() {
    return mActionRequest.data._14;
}

const sead::Vector3f& Weapon::getAttackPosMaybe() {
    return mActionRequest.data._8;
}

bool Weapon::hasAttackPosMaybe() {
    return mActionRequest.data._3c;
}

bool Weapon::isBowGuardPierce() {
    const auto* param = getParam()->getRes().mGParamList->getBow();
    return param && param->mIsGuardPierce.ref();
}

f32 Weapon::getBowArrowFirstSpeed() {
    return getParam()->getRes().mGParamList->getBow()->mArrowFirstSpeed.ref();
}

f32 Weapon::getBowArrowAcceleration() {
    return getParam()->getRes().mGParamList->getBow()->mArrowAcceleration.ref();
}

f32 Weapon::getBowArrowStabilitySpeed() {
    return getParam()->getRes().mGParamList->getBow()->mArrowStabilitySpeed.ref();
}

f32 Weapon::getBowArrowGravityPerFrameMaybe() {
    return getParam()->getRes().mGParamList->getBow()->mArrowGravity.ref() / 900.0f;
}

f32 Weapon::getBowArrowFallAcceleration() {
    return getParam()->getRes().mGParamList->getBow()->mArrowFallAcceleration.ref();
}

f32 Weapon::getBowArrowFallStabilitySpeed() {
    return getParam()->getRes().mGParamList->getBow()->mArrowFallStabilitySpeed.ref();
}

ksys::act::ActorWeapons* Weapon::getParentActorWeapons() {
    if (auto* actor = sead::DynamicCast<CombatActor>(getParentActor()))
        return actor->getWeapons();
    if (auto* npc = sead::DynamicCast<NPC>(getParentActor()))
        return npc->getWeapons();
    return nullptr;
}

bool Weapon::shouldKeepChildBulletOnDelete(ksys::act::Actor* child) {
    if (!child)
        return false;
    auto* bullet = sead::DynamicCast<Bullet>(child);
    return bullet && bullet->shouldKeepOnShooterDeleteMaybe();
}

bool Weapon::m226() {
    if (!isParentPlayer())
        return false;
    auto* player = sead::DynamicCast<PlayerBase>(getParentActor());
    if (!player)
        return false;
    return player->isRespawnFadedOutMaybe();
}

const sead::SafeString&
Weapon::getWeaponSubType(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return sead::SafeString::cEmptyString;
    return act::getWeaponSubType(weapon);
}

bool Weapon::hasParentActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->hasParentActor();
}

s32 Weapon::getShieldMirrorLevel(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return 0;
    const auto* param = weapon->getParam()->getRes().mGParamList->getShield();
    return param ? param->mMirrorLevel.ref() : 0;
}

bool Weapon::isShield(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->mType == WeaponType::Shield;
}

bool Weapon::isBlunt(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    const auto* param = actor->getParam()->getRes().mGParamList->getWeaponCommon();
    return param && param->mIsBlunt.ref();
}

bool Weapon::isPikohan(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    const auto* param = actor->getParam()->getRes().mGParamList->getWeaponCommon();
    return param && param->mIsPikohan.ref();
}

bool Weapon::isWeakBreaker(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    const auto* param = actor->getParam()->getRes().mGParamList->getWeaponCommon();
    return param && param->mIsWeakBreaker.ref();
}

bool Weapon::isMasterSwordWithHolderAtFullLife(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->isMasterSwordWithHolderAtFullLife();
}

f32 Weapon::getMasterSwordLifeClampedMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return 0.0f;
    return weapon->getMasterSwordHolderLifeClamped();
}

bool Weapon::isHeldMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->isHeldMaybe();
}

WeaponType Weapon::getWeaponType(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return WeaponType(-1);
    return weapon->mType;
}

f32 Weapon::getArrowChargeRate(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return 1.0f;
    return weapon->getParam()->getRes().mGParamList->getBow()->mArrowChargeRate.ref() *
           weapon->mModifierInfo.getRapidFireRate();
}

f32 Weapon::getArrowReloadRate(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return 1.0f;
    return weapon->getParam()->getRes().mGParamList->getBow()->mArrowReloadRate.ref() *
           (1.0f / weapon->mModifierInfo.getRapidFireRate());
}

const WeaponModifierInfo*
Weapon::getModifierInfo(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!sead::IsDerivedFrom<Weapon>(actor))
        return nullptr;
    return &static_cast<Weapon*>(actor)->mModifierInfo;
}

bool Weapon::isEquipStatePending(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->mRequest.data.type != RequestType::None || weapon->mRequest.data._e1;
}

s32 Weapon::getAttackPower(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return 0;
    return weapon->getAttackPower();
}

s32 Weapon::getGuardPowerWithModifierMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return 0;
    return weapon->getParam()->getRes().mGParamList->getWeaponCommon()->mGuardPower.ref() +
           weapon->mModifierInfo.getAddGuard();
}

bool Weapon::x_1(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->_1014 < 5;
}

bool Weapon::isTrueFormMasterSword(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->isTrueFormMasterSword();
}

bool Weapon::hasChemicalEnergyForUseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->hasChemicalEnergyForUse();
}

bool Weapon::checkForbidAttentionSignal(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (!weapon)
        return false;
    return weapon->checkForbidAttentionSignal();
}

bool Weapon::isHitEnemy(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor || !act::hasAttackInfo(actor))
        return false;

    const s32 num = getNumAttackInfo(actor);
    for (s32 i = 0; i < num; ++i) {
        if (ksys::act::isEnemyProfile(&getAttackInfo(actor, i)->target))
            return true;
    }
    return false;
}

void Weapon::setNoDrawTimerMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, s32 timer) {
    auto* weapon = sead::DynamicCast<Weapon>(accessor.getActor());
    if (weapon)
        weapon->mNoDrawTimerMaybe = timer;
}

struct WeaponShockwaveInfo {
    sead::Matrix34f mtx = sead::Matrix34f::ident;
    f32 power;
    f32 _34 = 0.0f;
    f32 scale = 1.0f;
    s32 attack_attr = 0;
};

// NON_MATCHING: different register allocation and scheduling
bool weaponShockwaveWakeUpActorAndSetAtk(ksys::act::BaseProcHandle* handle,
                                         const WeaponShockwaveInfo& info) {
    if (!handle->isProcReady())
        return false;

    auto* actor = sead::DynamicCast<ksys::act::Actor>(handle->releaseAndWakeProc());
    if (!actor)
        return false;

    const auto& params = actor->getRootAi()->getMapUnitParams();
    const s32 attack_attr = info.attack_attr;
    params.setAITreeVariable("AttackAttr", ksys::AIDefParamType::Int, attack_attr);
    const s32 attack_power = info.power;
    params.setAITreeVariable("AttackPower", ksys::AIDefParamType::Int, attack_power);
    const sead::Vector3f scale{info.scale, info.scale, info.scale};
    actor->setMatrix(info.mtx, &scale);
    return true;
}

bool launchPreparedBullet(ksys::act::BaseProcHandle* handle, Weapon* weapon,
                          const sead::Matrix34f& mtx, ksys::act::Actor* owner) {
    if (!handle->isProcReady())
        return false;

    auto* bullet = sead::DynamicCast<Bullet>(handle->releaseAndWakeProc());
    if (!bullet)
        return false;

    bullet->setMatrix(mtx, nullptr);
    auto* bullet_chemical = bullet->getChemical();
    auto* chemical = bullet->getChemicalStuff();
    if (bullet_chemical && chemical) {
        chemical->set190(1.0f);
        chemical->sub_7100D8EAB4(bullet_chemical->get68());
    }

    if (owner) {
        bullet->setAttackerMaybe(owner);
        bullet->setOwner(owner);
    } else if (auto* parent = weapon->getParentActor()) {
        bullet->setAttackerMaybe(parent);
        bullet->setOwner(parent);
    } else if (auto* actor = weapon->getUnkFB8Actor()) {
        bullet->setAttackerMaybe(actor);
        bullet->setOwner(actor);
    }
    return true;
}

bool MessageReceiver8000033::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x8000033);
}

bool MessageReceiverWeaponHitNoDamage::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x80000b5);
}

bool MessageReceiverArrowHitShield::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x80000bb);
}

}  // namespace uking::act
