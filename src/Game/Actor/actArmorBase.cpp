#include "Game/Actor/actArmorBase.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelAnimation.h>
#include <gsys/gsysModelUnit.h>
#include "Game/Actor/actArmorDefinitions.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Event/evtUtil.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmor.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmorEffect.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmorHead.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmorUpper.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSeriesArmor.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectShiekerStone.h"
#include "KingSystem/Utils/InitTimeInfo.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldTempMgr.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::act {

namespace {

[[maybe_unused]] ksys::util::InitConstants sInitConstants;

/// An effect that combines two other effects.
struct CombinedArmorEffect {
    CombinedArmorEffect(ArmorEffect effect_, ArmorEffect component1_, ArmorEffect component2_)
        : effect(effect_), component1(component1_), component2(component2_) {}

    ArmorEffect effect;
    ArmorEffect component1;
    ArmorEffect component2;
};

const sead::SafeArray<CombinedArmorEffect, 6> sCombinedArmorEffects{{
    {ArmorEffect::ResistBurnAndResistAncient, ArmorEffect::ResistBurn, ArmorEffect::ResistAncient},
    {ArmorEffect::ResistColdAndResistAncient, ArmorEffect::ResistCold, ArmorEffect::ResistAncient},
    {ArmorEffect::ResistElectricAndResistAncient, ArmorEffect::ResistElectric,
     ArmorEffect::ResistAncient},
    {ArmorEffect::SwimSpeedAndResistAncient, ArmorEffect::SwimSpeed, ArmorEffect::ResistAncient},
    {ArmorEffect::ResistHotAndWakeWind, ArmorEffect::ResistHot, ArmorEffect::WakeWind},
    {ArmorEffect::ClimbSpeedAndBeamPowerUp, ArmorEffect::ClimbSpeedHorizontalOnly,
     ArmorEffect::BeamPowerUp},
}};

}  // namespace

sead::SafeString ArmorDefaultName = "Armor_Default";

sead::SafeArray<sead::SafeString, 6> ArmorDefaultNames{{
    "Armor_Default_Head",
    "Armor_Default_Upper",
    "Armor_Default_Lower",
    "Armor_Default_Extra_00",
    "Armor_Default_Extra_01",
    "Item_Conductor",
}};

sead::SafeArray<sead::SafeString, 23> ArmorEffectNames{{
    "None",
    "ResistHot",
    "ResistBurn",
    "ResistCold",
    "ResistElectric",
    "ResistLightning",
    "SwimSpeed",
    "ClimbSpeed",
    "AttackUp",
    "Quietness",
    "SandMove",
    "SnowMove",
    "ResistAncient",
    "ResistBurnAndResistAncient",
    "ResistColdAndResistAncient",
    "ResistElectricAndResistAncient",
    "SwimSpeedAndResistAncient",
    "ResistFreeze",
    "WakeWind",
    "BeamPowerUp",
    "ClimbSpeedHorizontalOnly",
    "ResistHotAndWakeWind",
    "ClimbSpeedAndBeamPowerUp",
}};

sead::SafeArray<sead::SafeString, 24> ArmorSeriesNames{{
    "Zora",
    "Gerudo",
    "GerudoCloth",
    "Rito",
    "Goron",
    "Sheikah",
    "Stalfos",
    "Ancient",
    "Climb",
    "Rubber",
    "Power",
    "Korok",
    "AmiiboOcarinaOfTime",
    "AmiiboWindWaker",
    "AmiiboTwilightPrincess",
    "AmiiboSkywardSword",
    "AmiiboFirstHero",
    "AmiiboMajorasMask",
    "Black",
    "Tingle",
    "Phantom",
    "Collaboration",
    "PhantomGanon",
    "RoyalGuard",
}};

sead::SafeString ArmorDyeColor = "ArmorDyeColor";
sead::SafeString EnableDynamicColorChange = "EnableDynamicColorChange";

ArmorBase::ArmorBase(const CreateArg& arg) : Actor(arg) {
    _1c0 = 0;
    if (getName() != "Item_Conductor") {
        mJobHandlers[0] = nullptr;
        mJobHandlers[2] = nullptr;
    }
}

ArmorBase::~ArmorBase() = default;

bool ArmorBase::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    mBoneCopyBind.init(heap, mModel);
    return true;
}

void ArmorBase::onPreDeleteStart_(PrepareArg& arg) {
    mBoneCopyBind.finalize();
}

inline void ArmorBase::setBeltVisible(bool visible) {
    auto* model = mModel;
    const auto key = model->searchMaterial("Mt_Belt_B");
    model->getUnits()
        .unsafeAt(key.model_unit_index)
        ->mModelUnit->setMaterialVisible(key.material_index, visible);
}

ksys::act::BaseProc::InitResult ArmorBase::init_() {
    if (getProfile() != "ArmorUpper" || isAnyWeaponGuideFlagSet() ||
        getName() != "Armor_Default_Upper") {
        mIsBeltVisible = true;
    } else {
        setBeltVisible(false);
        mIsBeltVisible = false;
    }
    return InitResult::Ok;
}

bool isAnyWeaponGuideFlagSet() {
    bool attack = false;
    bool bow = false;
    bool shield = false;
    if (auto* gdm = ksys::gdt::Manager::instance()) {
        gdm->getParam().get().getBool2(&attack, "Guide_Attack");
        gdm->getParam().get().getBool2(&bow, "Guide_Bow");
        gdm->getParam().get().getBool2(&shield, "Guide_Shield");
    }
    return attack || bow || shield;
}

void ArmorBase::onEnterCalcInit() {}

void ArmorBase::preCalc() {
    if (getWearerActor())
        syncWithWearer();
}

/// Checks whether the actor is captured or being dragged by something.
static bool checkUnk(ksys::act::Actor* actor) {
    if (actor->get1a0())
        return true;
    auto* map_object = actor->getMapObject();
    return map_object && map_object->getFlags0().isOn(ksys::map::Object::Flag0::_20000);
}

void ArmorBase::m70() {
    if (getProfile() != "ArmorExtra2")
        return;

    syncWithWearer();
    if (!ksys::evt::hasActiveEvent())
        return;

    auto* wearer = getWearerActor();
    if (wearer && !checkUnk(wearer) && mXLink)
        mXLink->setFlag4(false);
}

inline bool ArmorBase::acquireUpperArmor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (auto* wearer = getWearerActor()) {
        if (auto* armors = wearer->getArmors())
            ksys::act::acquireActor(&armors->getUpperArmorLink(), accessor);
    }
    return accessor->hasProc();
}

inline const sead::SafeString& ArmorBase::getUpperArmorName() {
    ksys::act::ActorLinkConstDataAccess accessor;
    return acquireUpperArmor(&accessor) ? accessor.getName() : sead::SafeString::cEmptyString;
}

void ArmorBase::postCalc() {
    if (getProfile() == "ArmorExtra2") {
        mUpperArmorName = getUpperArmorName();
        return;
    }

    if (getWearerActor())
        syncWithWearer();
    else
        handleModelFadeInOutAndFadeDelete();
    syncASWithWearer();
    updateMantleMaterials();
    if (!mIsBeltVisible && isAnyWeaponGuideFlagSet()) {
        setBeltVisible(true);
        mIsBeltVisible = true;
    }
    updatePorchVisibility();
}

void ArmorBase::syncASWithWearer() {
    const sead::SafeString profile = getProfile();
    if (profile == "ArmorHead")
        return;

    auto* wearer = getWearerActor();
    if (!wearer)
        return;

    if (auto* chemical = wearer->getChemicalStuff()) {
        const f32 temperature = chemical->getTemperatureMaybe();
        mASList->x_6(temperature, 24, 0);
    } else if (auto* world_mgr = ksys::world::Manager::instance()) {
        if (auto* temp_mgr = world_mgr->getTempMgr()) {
            const f32 temperature = temp_mgr->get40();
            mASList->x_6(temperature, 24, 0);
        }
    }

    const s32 slot = wearer->getActorFlags2().isOn(ActorFlag2::_200) ? 2 : 4;
    auto* wearer_as_list = wearer->getASList();
    if (ksys::as::getNumSlotsMaybe(wearer_as_list->getSlots()) > slot)
        mASList->syncWithMaybe(wearer_as_list, 0, slot, 0, 0);
}

static bool isMaterialVisible(const gsys::Model* model, const gsys::MaterialAccessKey& key) {
    return model->getUnits()
        .unsafeAt(key.model_unit_index)
        ->mModelUnit->isMaterialVisible(key.material_index);
}

static void setMaterialVisible(gsys::Model* model, const gsys::MaterialAccessKey& key,
                               bool visible) {
    model->getUnits()
        .unsafeAt(key.model_unit_index)
        ->mModelUnit->setMaterialVisible(key.material_index, visible);
}

void ArmorBase::updateMantleMaterials() {
    if (getProfile() != "ArmorUpper")
        return;

    auto* model = mModel;
    if (!model)
        return;

    if (mArmors && mArmors->isSelfMantleDisabled()) {
        const auto key = model->searchMaterial("Mt_Mant");
        if (key.isValid()) {
            if (mArmors->hasHeadMantle() && isMaterialVisible(model, key))
                setMaterialVisible(model, key, false);
            else if (!mArmors->hasHeadMantle() && !isMaterialVisible(model, key))
                setMaterialVisible(model, key, true);
        }

        const auto key_b = model->searchMaterial("Mt_Mant_B");
        if (key_b.isValid()) {
            if (!mArmors->hasHeadMantle() && isMaterialVisible(model, key_b))
                setMaterialVisible(model, key_b, false);
            else if (mArmors->hasHeadMantle() && !isMaterialVisible(model, key_b))
                setMaterialVisible(model, key_b, true);
        }
    } else {
        const auto key = model->searchMaterial("Mt_Mant");
        if (key.isValid() && !isMaterialVisible(model, key))
            setMaterialVisible(model, key, true);

        const auto key_b = model->searchMaterial("Mt_Mant_B");
        if (key_b.isValid() && isMaterialVisible(model, key_b))
            setMaterialVisible(model, key_b, false);
    }
}

static bool isDispOffPorch(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor || !actor->getParam()->getRes().mGParamList)
        return false;
    auto* upper = actor->getParam()->getRes().mGParamList->getArmorUpper();
    return upper && upper->mIsDispOffPorch.ref();
}

void ArmorBase::updatePorchVisibility() {
    if (getProfile() != "ArmorExtra0" && getProfile() != "ArmorExtra1")
        return;

    auto* wearer = getWearerActor();
    if (!wearer || wearer->getActorFlags2().isOn(ActorFlag2::_20))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (acquireUpperArmor(&accessor))
        mActorFlags2.change(ActorFlag2::_20, isDispOffPorch(accessor));
}

int ArmorBase::getCalcTiming() {
    if (getProfile() == "ArmorExtra2")
        return 0;
    return 1;
}

ksys::act::Actor* ArmorBase::getWearerActor() {
    if (mWearerLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mWearerLink, &accessor);
        if (accessor.isStateCalc() || accessor.isPlayerProfile() ||
            accessor.getProfile() == "PauseMenuPlayer") {
            return accessor.getActor();
        }
    }
    return nullptr;
}

void ArmorBase::setWearer(ksys::act::Actor* wearer) {
    if (wearer)
        mWearerLink.acquire(wearer, false);
    else
        mWearerLink.reset();

    if (auto* player_link = ksys::act::ActorSystem::instance()->getPlayerLink())
        mModel->setXluZPrePassID(u16(player_link->m313()));
}

ksys::act::Chemical* ArmorBase::getChemicalStuff() {
    if (auto* wearer = getWearerActor())
        return wearer->getChemicalStuff();
    return nullptr;
}

const sead::SafeString& ArmorBase::getShiekerStoneNodeNameWithWaist() const {
    if (getProfile() != "ArmorExtra2" || !mActorParam->getRes().mGParamList)
        return sead::SafeString::cEmptyString;
    auto* stone = mActorParam->getRes().mGParamList->getShiekerStone();
    return stone ? stone->mNodeNameWithWaist.ref() : sead::SafeString::cEmptyString;
}

const sead::SafeString& ArmorBase::getShiekerStoneNodeNameWithHand() const {
    if (getProfile() != "ArmorExtra2" || !mActorParam->getRes().mGParamList)
        return sead::SafeString::cEmptyString;
    auto* stone = mActorParam->getRes().mGParamList->getShiekerStone();
    return stone ? stone->mNodeNameWithHand.ref() : sead::SafeString::cEmptyString;
}

bool ArmorBase::getShiekerStoneTransOffsetWithWaist(sead::Vector3f* offset) {
    if (getProfile() != "ArmorExtra2") {
        *offset = sead::Vector3f::zero;
        return false;
    }

    auto* gparam = mActorParam->getRes().mGParamList;
    if (!gparam)
        return false;
    auto* stone = gparam->getShiekerStone();
    if (!stone)
        return false;

    *offset = stone->mTransOffsetWithWaist.ref();
    sead::Vector3f upper_offset;
    getUpperArmorShiekerStoneTransOffset(&upper_offset);
    *offset += upper_offset;
    return true;
}

static const sead::Vector3f&
getShiekerStoneTransOffset(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor || !actor->getParam()->getRes().mGParamList)
        return sead::Vector3f::zero;
    auto* upper = actor->getParam()->getRes().mGParamList->getArmorUpper();
    return upper ? upper->mShiekerStoneTransOffset.ref() : sead::Vector3f::zero;
}

bool ArmorBase::getUpperArmorShiekerStoneTransOffset(sead::Vector3f* offset) {
    if (getProfile() != "ArmorExtra2") {
        *offset = sead::Vector3f::zero;
        return false;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (acquireUpperArmor(&accessor)) {
        *offset = getShiekerStoneTransOffset(accessor);
        return true;
    }
    *offset = sead::Vector3f::zero;
    return false;
}

bool ArmorBase::getShiekerStoneRotOffsetWithWaist(sead::Vector3f* offset) {
    if (getProfile() != "ArmorExtra2") {
        *offset = sead::Vector3f::zero;
        return false;
    }

    auto* gparam = mActorParam->getRes().mGParamList;
    if (!gparam)
        return false;
    auto* stone = gparam->getShiekerStone();
    if (!stone)
        return false;

    *offset = stone->mRotOffsetWithWaist.ref();
    sead::Vector3f upper_offset;
    getUpperArmorShiekerStoneRotOffset(&upper_offset);
    *offset += upper_offset;
    offset->x = sead::Mathf::deg2rad(offset->x);
    offset->y = sead::Mathf::deg2rad(offset->y);
    offset->z = sead::Mathf::deg2rad(offset->z);
    return true;
}

static const sead::Vector3f&
getShiekerStoneRotOffset(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor || !actor->getParam()->getRes().mGParamList)
        return sead::Vector3f::zero;
    auto* upper = actor->getParam()->getRes().mGParamList->getArmorUpper();
    return upper ? upper->mShiekerStoneRotOffset.ref() : sead::Vector3f::zero;
}

bool ArmorBase::getUpperArmorShiekerStoneRotOffset(sead::Vector3f* offset) {
    if (getProfile() != "ArmorExtra2") {
        *offset = sead::Vector3f::zero;
        return false;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (acquireUpperArmor(&accessor)) {
        *offset = getShiekerStoneRotOffset(accessor);
        return true;
    }
    *offset = sead::Vector3f::zero;
    return false;
}

bool ArmorBase::getShiekerStoneTransOffsetWithHand(sead::Vector3f* offset) const {
    if (getProfile() != "ArmorExtra2") {
        *offset = sead::Vector3f::zero;
        return false;
    }

    auto* gparam = mActorParam->getRes().mGParamList;
    if (!gparam)
        return false;
    auto* stone = gparam->getShiekerStone();
    if (!stone)
        return false;
    *offset = stone->mTransOffsetWithHand.ref();
    return true;
}

bool ArmorBase::getShiekerStoneRotOffsetWithHand(sead::Vector3f* offset) const {
    if (getProfile() != "ArmorExtra2") {
        *offset = sead::Vector3f::zero;
        return false;
    }

    auto* gparam = mActorParam->getRes().mGParamList;
    if (!gparam)
        return false;
    auto* stone = gparam->getShiekerStone();
    if (!stone)
        return false;
    *offset = stone->mRotOffsetWithHand.ref();
    offset->x = sead::Mathf::deg2rad(offset->x);
    offset->y = sead::Mathf::deg2rad(offset->y);
    offset->z = sead::Mathf::deg2rad(offset->z);
    return true;
}

bool ArmorBase::hasUpperArmorChanged() {
    if (getProfile() != "ArmorExtra2")
        return false;

    const sead::SafeString name = getUpperArmorName();
    return name != mUpperArmorName;
}

void ArmorBase::applyDyeColor(const s32& color) {
    if (!mEnableDynamicColorChange)
        return;
    if (u32(color) >= 16)
        return;

    auto* model = mModel;
    mDyeColor = color;
    if (!model)
        return;

    auto* animation = model->getAnimation();
    if (!animation)
        return;

    const auto& anms = animation->getMaterialAnms();
    if (anms.size() >= 2) {
        const s32 idx1 = anms.size() - 1;
        const auto key1 = anms[idx1].key;
        if (key1.isValid())
            animation->setMaterialAnmFrame(idx1, mDyeColor);

        const s32 idx2 = anms.size() - 2;
        const auto key2 = anms[idx2].key;
        if (key2.isValid())
            animation->setMaterialAnmFrame(idx2, mDyeColor);

        model->applyAnimationTo(model, 2);
    }
}

void ArmorBase::syncWithWearer() {
    x_57(getWearerActor());
    if (getProfile() == "ArmorExtra2" && mXLink)
        mXLink->setFlag4(true);
}

bool ArmorBase::m86() {
    if (getWearerActor() && getWearerActor()->checkFlag(ActorFlag::_2b))
        return false;
    return Actor::m86();
}

s32 ArmorBase::getDefenceAddLevel(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return 0;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorDefenceAddLevel(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmor()->mDefenceAddLevel.ref();
}

const sead::SafeString&
ArmorBase::getSeriesType(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return sead::SafeString::cEmptyString;
    return actor->getParam()->getRes().mGParamList->getSeriesArmor()->mSeriesType.ref();
}

bool ArmorBase::isCompBonusEnabled(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getSeriesArmorEnableCompBonus(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getSeriesArmor()->mEnableCompBonus.ref();
}

bool ArmorBase::hasHeadMantle(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return getHeadMantleType(accessor) > 0;
}

s32 ArmorBase::getHeadMantleType(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return 0;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorHeadMantleType(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmorHead()->mMantleType.ref();
}

bool ArmorBase::isSelfMantleDisabled(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorUpperDisableSelfMantle(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmorUpper()->mDisableSelfMantle.ref();
}

s32 ArmorBase::getUseMantleType(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return 0;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorUpperUseMantleType(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmorUpper()->mUseMantleType.ref();
}

const char* ArmorBase::getEffectType(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return "";

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorEffectEffectType(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmorEffect()->mEffectType.ref().cstr();
}

static inline s32 getEffectLevelImpl(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return 0;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorEffectEffectLevel(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmorEffect()->mEffectLevel.ref();
}

s32 ArmorBase::getEffectLevel(const ksys::act::ActorLinkConstDataAccess& accessor,
                              const sead::SafeString& effect) {
    const sead::SafeString type = getEffectType(accessor);
    if (type == effect)
        return getEffectLevelImpl(accessor);

    for (const auto& combined : sCombinedArmorEffects) {
        if (type == ArmorEffectNames[s32(combined.effect)]) {
            if (effect == ArmorEffectNames[s32(combined.component1)] ||
                effect == ArmorEffectNames[s32(combined.component2)]) {
                return getEffectLevelImpl(accessor);
            }
            break;
        }
    }
    return 0;
}

bool ArmorBase::hasAncientPowUp(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorEffectAncientPowUp(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmorEffect()->mAncientPowUp.ref();
}

bool ArmorBase::isClimbWaterfallEnabled(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorEffectEnableClimbWaterfall(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmorEffect()->mEnableClimbWaterfall.ref();
}

bool ArmorBase::isSpinAttackEnabled(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;

    if (actor->getParam()->getActorName().isEmpty()) {
        const char* name = actor->getName().getStringTop();
        return ksys::act::getArmorEffectEnableSpinAttack(ksys::act::InfoData::instance(), name);
    }
    return actor->getParam()->getRes().mGParamList->getArmorEffect()->mEnableSpinAttack.ref();
}

const sead::SafeString&
ArmorBase::getHeadMaskType(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return sead::SafeString::cEmptyString;
    return actor->getParam()->getRes().mGParamList->getArmorHead()->mMaskType.ref();
}

void ArmorBase::getAffectRotOffsetShield(const ksys::act::ActorLinkConstDataAccess& accessor,
                                         sead::Vector3f* offset) {
    auto* armor = sead::DynamicCast<ArmorBase>(accessor.getActor());
    if (armor && !armor->getParam()->getActorName().isEmpty())
        *offset = armor->getParam()->getRes().mGParamList->getArmor()->mAffectRotOffsetShield.ref();
    else
        *offset = sead::Vector3f::zero;
}

void ArmorBase::getAffectTransOffsetShield(const ksys::act::ActorLinkConstDataAccess& accessor,
                                           sead::Vector3f* offset) {
    auto* armor = sead::DynamicCast<ArmorBase>(accessor.getActor());
    if (armor && !armor->getParam()->getActorName().isEmpty())
        *offset =
            armor->getParam()->getRes().mGParamList->getArmor()->mAffectTransOffsetShield.ref();
    else
        *offset = sead::Vector3f::zero;
}

s32 ArmorBase::getDyeColor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* armor = sead::DynamicCast<ArmorBase>(accessor.getActor());
    return armor ? armor->mDyeColor : -1;
}

}  // namespace uking::act
