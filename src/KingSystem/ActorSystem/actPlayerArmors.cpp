#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "Game/Actor/actArmorBase.h"
#include "Game/Actor/actArmorDefinitions.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Physics/Cloth/physClothSet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmor.h"
#include "KingSystem/Sound/sndEquipSoundMgr.h"
#include "KingSystem/Sound/sndInfoData.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageDispatcher.h"

namespace ksys::act {

using uking::act::ArmorBase;
using uking::act::ArmorEffect;
using uking::act::ArmorEffectNames;
using uking::act::ArmorSeries;
using uking::act::ArmorSeriesNames;

namespace {

/// The number of slots for regular pieces of armor (head, upper and lower).
constexpr s32 cNumArmorSlots = 3;

}  // namespace

PlayerArmors::PlayerArmors(bool a1) : _130(a1) {}

PlayerArmors::~PlayerArmors() {
    deleteAll();
}

void PlayerArmors::deleteAll() {
    for (s32 i = 0; i < NumSlots; ++i) {
        if (mHandles[i].isAllocatedOrFailed())
            mHandles[i].deleteProc();

        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[i], &accessor);
        if (!accessor.isDoNotDeleteFlagSet())
            accessor.deleteLater(BaseProc::DeleteReason::_0);
        mLinks[i].reset();
    }
}

void PlayerArmors::setActor(Actor* actor) {
    mActor = actor;
}

void PlayerArmors::wakeUpExtras() {
    ActorLinkConstDataAccess accessor;
    if (acquireActor(&mLinks[3], &accessor))
        accessor.wakeUp(BaseProc::SleepWakeReason::_0);
    if (acquireActor(&mLinks[4], &accessor))
        accessor.wakeUp(BaseProc::SleepWakeReason::_0);
    if (acquireActor(&mLinks[5], &accessor))
        accessor.wakeUp(BaseProc::SleepWakeReason::_0);
}

void PlayerArmors::sleepConductor() {
    ActorLinkConstDataAccess accessor;
    if (acquireActor(&mLinks[5], &accessor))
        accessor.sleep(BaseProc::SleepWakeReason::_0);
}

inline void PlayerArmors::updateSetBonuses() {
    mSetBonuses.makeAllZero();
    if (isCompBonusEnabled())
        getArmorSetFlags(&mSetBonuses, mSetSeriesType);
}

void PlayerArmors::updateRequestedArmors() {
    if (mNeedsHiddenMaterialUpdate) {
        updateHiddenMaterials();
        mNeedsHiddenMaterialUpdate = false;
    }

    for (s32 i = 0; i < NumSlots; ++i) {
        if (mHandles[i].isProcReady()) {
            ActorLinkConstDataAccess accessor;
            if (acquireActor(&mLinks[i], &accessor)) {
                if (!accessor.isDoNotDeleteFlagSet())
                    accessor.deleteLater(BaseProc::DeleteReason::_0);
                mLinks[i].reset();
            }

            auto* armor = sead::DynamicCast<ArmorBase>(mHandles[i].releaseAndWakeProc());
            armor->setWearer(mActor);
            armor->setArmors(this);
            armor->bindPauseMenuPlayerModel();
            mNeedsHiddenMaterialUpdate = true;
            mLinks[i].acquire(armor, false);
            updateSetSeriesType();
            updateSetBonuses();

            if (mNotifySlots.isOnBit(i)) {
                mNotifySlots.makeAllZero();
                const auto flags = mActor->getActorFlags2();
                if (i < cNumArmorSlots && !flags.isOn(Actor::ActorFlag2::_20)) {
                    const bool is_default = armor->getName().startsWith("Armor_Default");
                    mTransceiver.sendMessage(*mActor->getMesTransceiverId(),
                                             MessageType(is_default ? 0x4000003 : 0x4000002),
                                             nullptr, true);
                }
            }
        } else if (mHandles[i].hasProcCreationFailed()) {
            mHandles[i].deleteProcIfFailed();
        }
    }
}

void PlayerArmors::updateHiddenMaterials() {
    auto* model = mActor->getModel();
    if (!model)
        return;

    gfx::System::instance()->updateHiddenMaterials(model, nullptr, true);
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        ActorLinkConstDataAccess accessor;
        if (!acquireActor(&mLinks[i], &accessor))
            continue;
        auto* armor = accessor.getActor();
        if (armor && armor->getModel())
            gfx::System::instance()->updateHiddenMaterials(model, armor->getModel(), false);
    }
}

void PlayerArmors::updateSetSeriesType() {
    if (!mLinks[0].hasProc()) {
        mSetSeriesType = sead::SafeString::cEmptyString;
        return;
    }

    {
        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[0], &accessor);
        if (!ArmorBase::getHeadMaskType(accessor).isEmpty()) {
            mSetSeriesType = ArmorBase::getHeadMaskType(accessor);
            return;
        }

        mSetSeriesType = ArmorBase::getSeriesType(accessor);
        if (mSetSeriesType.isEmpty())
            return;
    }

    for (s32 i = 1; i < cNumArmorSlots; ++i) {
        if (!mLinks[i].hasProc()) {
            mSetSeriesType = sead::SafeString::cEmptyString;
            return;
        }

        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[i], &accessor);
        if (mSetSeriesType != ArmorBase::getSeriesType(accessor)) {
            mSetSeriesType = sead::SafeString::cEmptyString;
            return;
        }
    }
}

void PlayerArmors::setArmor(s32 slot, ArmorBase* armor, bool sleep) {
    if (!armor)
        return;

    ActorLinkConstDataAccess accessor;
    if (acquireActor(&mLinks[slot], &accessor) && !accessor.isDoNotDeleteFlagSet())
        accessor.deleteLater(BaseProc::DeleteReason::_0);
    mLinks[slot].reset();

    if (sleep)
        armor->sleep(BaseProc::SleepWakeReason::_0);
    else
        armor->wakeUp(BaseProc::SleepWakeReason::_0);

    armor->setWearer(mActor);
    armor->setArmors(this);
    armor->bindPauseMenuPlayerModel();

    if (mActor) {
        if (mActor->getName().findIndex("Player") != -1) {
            armor->clearFadeInCreate();
            armor->getActorFlags2().set(Actor::ActorFlag2::_2000);
        }
        if (isInDemoMaybe(mActor))
            armor->m118(false);
    }

    mLinks[slot].acquire(armor, false);
    updateSetSeriesType();
    updateSetBonuses();

    const char* user = InfoData::instance()->getSLinkUser(armor->getName().cstr());
    const auto info = snd::InfoData::instance()->getInfo(user);
    const auto material = snd::InfoData::instance()->getEquipSoundSettingEquipMaterial(info);
    switch (slot) {
    case 0:
        snd::EquipSoundMgr::instance()->setHeadMaterial(material);
        break;
    case 1:
        snd::EquipSoundMgr::instance()->setUpperMaterial(material);
        break;
    case 2:
        snd::EquipSoundMgr::instance()->setLowerMaterial(material);
        break;
    }
}

void PlayerArmors::createArmor(s32 slot, const char* name, s32 dye_color, sead::Heap* heap,
                               bool system_bits, bool sleep_after_init) {
    ActorLinkConstDataAccess accessor;
    if (acquireActor(&mLinks[slot], &accessor) && !accessor.isDoNotDeleteFlagSet())
        accessor.deleteLater(BaseProc::DeleteReason::_0);
    mLinks[slot].reset();

    InstParamPack params;
    if (mActor) {
        params->addPosition(mActor->getMtx().getTranslation());
        if (mActor->getActorFlags2().isOn(Actor::ActorFlag2::_200))
            params->addPlayerControl();
        params->addDisableCapture();
    }
    if (InfoData::instance()->hasTag(name, tags::ArmorDye))
        params->add(dye_color, "ArmorDyeColor");
    if (system_bits)
        params->addSystemBits();

    auto* armor = sead::DynamicCast<ArmorBase>(
        ActorCreator::instance()->createActor(name, heap, &params, sleep_after_init, false));
    if (!armor)
        return;

    armor->setWearer(mActor);
    armor->setArmors(this);
    armor->bindPauseMenuPlayerModel();

    if (mActor) {
        if (mActor->getName().findIndex("Player") != -1) {
            armor->clearFadeInCreate();
            armor->getActorFlags2().set(Actor::ActorFlag2::_2000);
        }
        if (isInDemoMaybe(mActor))
            armor->sub_71011C9964(mActor);
    }

    mLinks[slot].acquire(armor, false);
    updateSetSeriesType();
    updateSetBonuses();
    updateHiddenMaterials();

    const char* user = InfoData::instance()->getSLinkUser(armor->getName().cstr());
    const auto info = snd::InfoData::instance()->getInfo(user);
    const auto material = snd::InfoData::instance()->getEquipSoundSettingEquipMaterial(info);
    switch (slot) {
    case 0:
        snd::EquipSoundMgr::instance()->setHeadMaterial(material);
        break;
    case 1:
        snd::EquipSoundMgr::instance()->setUpperMaterial(material);
        break;
    case 2:
        snd::EquipSoundMgr::instance()->setLowerMaterial(material);
        break;
    }
}

void PlayerArmors::requestCreateArmor(s32 slot, const char* name, s32 dye_color, sead::Heap* heap,
                                      bool notify) {
    auto& handle = mHandles[slot];
    if (handle.isAllocatedOrFailed())
        handle.deleteProc();

    ActorLinkConstDataAccess accessor;
    if (acquireActor(&mLinks[slot], &accessor) && accessor.getName() == name &&
        ArmorBase::getDyeColor(accessor) == dye_color) {
        // The armor has not changed.
        if (notify && !mActor->getActorFlags2().isOn(Actor::ActorFlag2::_20) &&
            !accessor.getName().startsWith("Armor_Default") &&
            accessor.getName() != "Item_Conductor") {
            mTransceiver.sendMessage(*mActor->getMesTransceiverId(), MessageType(0x4000002),
                                     nullptr, true);
        }
        return;
    }

    if (notify)
        mNotifySlots.setBit(slot);

    InstParamPack params;
    if (InfoData::instance()->hasTag(name, tags::ArmorDye))
        params->add(dye_color, "ArmorDyeColor");
    params->addPlayerControl();
    params->addResourceLane(2);
    ActorCreator::instance()->requestCreateActor(name, heap, &handle, &params, nullptr, 2);
}

bool PlayerArmors::hasNoPendingRequest() const {
    for (s32 i = 0; i < NumSlots; ++i) {
        if (mHandles[i].isAllocatedOrFailed())
            return false;
    }
    return true;
}

s32 PlayerArmors::getDyeColor(s32 slot) {
    if (slot >= cNumArmorSlots || !mLinks[slot].hasProc())
        return -1;

    ActorLinkConstDataAccess accessor;
    acquireActor(&mLinks[slot], &accessor);
    return ArmorBase::getDyeColor(accessor);
}

void PlayerArmors::getArmorName(s32 slot, sead::BufferedSafeString* name) {
    if (mLinks[slot].hasProc()) {
        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[slot], &accessor);
        name->copy(accessor.getName());
    } else {
        name->copy(uking::act::ArmorDefaultNames[slot]);
    }
}

s32 PlayerArmors::getNumDyeableArmors() {
    s32 count = 0;
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        sead::FixedSafeString<64> name;
        getArmorName(i, &name);
        count += InfoData::instance()->hasTag(name.cstr(), tags::ArmorDye);
    }
    return count;
}

bool PlayerArmors::isAnyArmorDefault() {
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        sead::FixedSafeString<64> name;
        getArmorName(i, &name);
        if (name.startsWith("Armor_Default"))
            return true;
    }
    return false;
}

bool PlayerArmors::hasHeadMantle() {
    if (!mLinks[0].hasProc())
        return false;

    ActorLinkConstDataAccess accessor;
    acquireActor(&mLinks[0], &accessor);
    return ArmorBase::hasHeadMantle(accessor);
}

s32 PlayerArmors::getHeadMantleType() {
    if (!mLinks[0].hasProc())
        return 0;

    ActorLinkConstDataAccess accessor;
    acquireActor(&mLinks[0], &accessor);
    return ArmorBase::getHeadMantleType(accessor);
}

bool PlayerArmors::isSelfMantleDisabled() {
    if (!mLinks[1].hasProc())
        return false;

    ActorLinkConstDataAccess accessor;
    acquireActor(&mLinks[1], &accessor);
    return ArmorBase::isSelfMantleDisabled(accessor);
}

s32 PlayerArmors::getUseMantleType() {
    if (!mLinks[1].hasProc())
        return 0;

    ActorLinkConstDataAccess accessor;
    acquireActor(&mLinks[1], &accessor);
    return ArmorBase::getUseMantleType(accessor);
}

KSYS_ALWAYS_INLINE inline s32 PlayerArmors::getEffectLevelSum(ArmorEffect effect) {
    s32 level = 0;
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            level += ArmorBase::getEffectLevel(accessor, ArmorEffectNames[s32(effect)]);
        }
    }
    return level;
}

s32 PlayerArmors::getResistHotLevel() {
    const s32 level = getEffectLevelSum(ArmorEffect::ResistHot);
    if (mSetBonuses.isOn(ArmorSetBonus::ResistHot) && level == 0)
        return 1;
    return level;
}

const sead::TypedBitFlag<ArmorSetBonus>& PlayerArmors::getSetBonuses() const {
    return mSetBonuses;
}

s32 PlayerArmors::getResistBurnLevel() {
    return getEffectLevelSum(ArmorEffect::ResistBurn);
}

s32 PlayerArmors::getResistColdLevel() {
    return getEffectLevelSum(ArmorEffect::ResistCold);
}

s32 PlayerArmors::getResistFreezeLevel() {
    return getEffectLevelSum(ArmorEffect::ResistFreeze);
}

s32 PlayerArmors::getResistElectricLevel() {
    if (getResistLightningLevel() > 0)
        return 3;
    return getEffectLevelSum(ArmorEffect::ResistElectric);
}

s32 PlayerArmors::getResistLightningLevel() {
    return getEffectLevelSum(ArmorEffect::ResistLightning);
}

s32 PlayerArmors::getSwimSpeedLevel() {
    return getEffectLevelSum(ArmorEffect::SwimSpeed);
}

s32 PlayerArmors::getClimbSpeedLevel() {
    return getEffectLevelSum(ArmorEffect::ClimbSpeed);
}

s32 PlayerArmors::getAttackUpLevel() {
    return getEffectLevelSum(ArmorEffect::AttackUp);
}

s32 PlayerArmors::getDefenceAddLevel() {
    s32 level = 0;
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            level += ArmorBase::getDefenceAddLevel(accessor);
        }
    }
    return level;
}

s32 PlayerArmors::getQuietnessLevel() {
    return getEffectLevelSum(ArmorEffect::Quietness);
}

s32 PlayerArmors::getSandMoveLevel() {
    return getEffectLevelSum(ArmorEffect::SandMove);
}

s32 PlayerArmors::getSnowMoveLevel() {
    return getEffectLevelSum(ArmorEffect::SnowMove);
}

s32 PlayerArmors::getResistAncientLevel() {
    return getEffectLevelSum(ArmorEffect::ResistAncient);
}

bool PlayerArmors::hasAncientPowUpEffect() {
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            if (ArmorBase::hasAncientPowUp(accessor))
                return true;
        }
    }
    return false;
}

bool PlayerArmors::isClimbWaterfallEnabled() {
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            if (ArmorBase::isClimbWaterfallEnabled(accessor))
                return true;
        }
    }
    return false;
}

bool PlayerArmors::isSpinAttackEnabled() {
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            if (ArmorBase::isSpinAttackEnabled(accessor))
                return true;
        }
    }
    return false;
}

s32 PlayerArmors::getClimbSpeedHorizontalOnlyLevel() {
    return getEffectLevelSum(ArmorEffect::ClimbSpeedHorizontalOnly);
}

bool PlayerArmors::hasWakeWindArmorEffect() {
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            if (ArmorBase::getEffectLevel(accessor, ArmorEffectNames[s32(ArmorEffect::WakeWind)]) >
                0)
                return true;
        }
    }
    return false;
}

bool PlayerArmors::hasBeamPowerUpEffect() {
    if (mSetBonuses.isOn(ArmorSetBonus::MasterSwordBeamUp))
        return true;

    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            if (ArmorBase::getEffectLevel(accessor,
                                          ArmorEffectNames[s32(ArmorEffect::BeamPowerUp)]) > 0)
                return true;
        }
    }
    return false;
}

bool PlayerArmors::isCompBonusEnabled() {
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            if (!ArmorBase::isCompBonusEnabled(accessor))
                return false;
        }
    }
    return true;
}

void PlayerArmors::getSeriesType(s32 slot, sead::BufferedSafeString* series) {
    if (mLinks[slot].hasProc()) {
        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[slot], &accessor);
        series->copy(ArmorBase::getSeriesType(accessor));
    } else {
        series->copy("");
    }
}

bool PlayerArmors::isSeriesType(s32 slot, const sead::SafeString& series) {
    sead::FixedSafeString<64> type;
    getSeriesType(slot, &type);
    return series == type;
}

bool PlayerArmors::isWearingGerudoCloth() {
    const auto& gerudo_cloth = ArmorSeriesNames[s32(ArmorSeries::GerudoCloth)];
    if (mSetSeriesType == gerudo_cloth)
        return true;

    if (!isSeriesType(1, gerudo_cloth))
        return false;

    const sead::SafeString thunder = "Thunder";
    if (!isSeriesType(0, gerudo_cloth) && !isSeriesType(0, thunder))
        return false;

    const sead::SafeString desert = "Desert";
    const sead::SafeString snow = "Snow";
    if (!isSeriesType(2, gerudo_cloth) && !isSeriesType(2, desert) && !isSeriesType(2, snow))
        return false;
    return true;
}

void PlayerArmors::getHeadMaskType(s32 slot, sead::BufferedSafeString* type) {
    if (mLinks[slot].hasProc()) {
        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[slot], &accessor);
        type->copy(ArmorBase::getHeadMaskType(accessor));
    } else {
        type->copy("");
    }
}

void PlayerArmors::sleep(BaseProc::SleepWakeReason reason) {
    for (s32 i = 0; i < NumSlots; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            accessor.sleep(reason);
        }
    }
}

void PlayerArmors::wakeUp(BaseProc::SleepWakeReason reason) {
    bool has_portable_unit = false;
    s32 num_slots = cNumArmorSlots;
    if (auto* gdm = gdt::Manager::instance()) {
        gdm->getParam().get().getBool2(&has_portable_unit, "IsGet_PortableUnit");
        if (has_portable_unit)
            num_slots = NumSlots;
    }

    for (s32 i = 0; i < num_slots; ++i) {
        ActorLinkConstDataAccess accessor;
        if (acquireActor(&mLinks[i], &accessor))
            accessor.wakeUp(reason);
    }
}

void PlayerArmors::sendMessage4000001() {
    for (s32 i = 0; i < cNumArmorSlots; ++i) {
        if (!mLinks[i].hasProc())
            continue;

        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[i], &accessor);
        if (!MessageDispatcher::instance())
            continue;

        const bool processing = MessageDispatcher::instance()->isProcessingOnCurrentThread();
        const auto& id = *accessor.getMessageTransceiverId();
        if (processing)
            mTransceiver.sendMessageOnProcessingThread(id, MessageType(0x4000001), nullptr, true);
        else
            mTransceiver.sendMessage(id, MessageType(0x4000001), nullptr, true);
    }
}

void PlayerArmors::setPodCollisionEnabled(bool enabled, bool force) {
    if (mIsPodCollisionEnabled == enabled && !force)
        return;

    auto* armor = sead::DynamicCast<Actor>(mLinks[0].getProc(nullptr, nullptr));
    if (armor && armor->getPhysics() && armor->getPhysics()->getClothSet()) {
        auto* cloth_set = armor->getPhysics()->getClothSet();
        const s32 idx = cloth_set->findCloth(
            armor->getParam()->getRes().mGParamList->getArmor()->mWindScaleMesh.ref());
        if (enabled) {
            cloth_set->sub_710121952C("Collidable_Pod_A");
            if (idx != -1) {
                cloth_set->getCloth(idx).setWindScale(
                    armor->getParam()->getRes().mGParamList->getArmor()->mWindScale.ref());
            }
        } else {
            cloth_set->sub_71012197E0("Collidable_Pod_A");
            if (idx != -1)
                cloth_set->getCloth(idx).setWindScale(1.0f);
        }
    }

    mIsPodCollisionEnabled = enabled;
}

void PlayerArmors::sub_7100E31B9C(void* arg) {
    for (s32 i = 0; i < NumSlots; ++i) {
        if (auto* actor = sead::DynamicCast<Actor>(mLinks[i].getProc(nullptr, nullptr)))
            actor->x_17(arg);
    }
}

}  // namespace ksys::act
