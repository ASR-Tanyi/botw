#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actCommonDamageStatus.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actActorAtk.h"
#include "Game/Actor/actActorContactCollector.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDropData.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::act {

CombatActor::CombatActor(const CreateArg& arg) : DynamicActor(arg), mWeapons(this) {
    _1c0 = 2;
}

CombatActor::~CombatActor() = default;

inline Weapon* CombatActor::getEquippedWeapon(s32 idx) {
    return sead::DynamicCast<Weapon>(getWeapons()->getEquippedWeapon(idx));
}

bool CombatActor::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    if (!constructActorAtk(heap))
        return false;

    initRagdollHelper(heap);
    if (!initContactCollector(heap))
        return false;

    if (getContactCollector() && mContactCollector && !mContactCollector->init(heap, nullptr))
        return false;

    return createDamageMgr(heap);
}

void CombatActor::preDelete2_(const PreDeleteArg& arg) {
    if (mContactCollector) {
        mContactCollector->free();
        delete mContactCollector;
        mContactCollector = nullptr;
    }
    destroyActorAtk();
    destroyDamageMgr();
    deleteRagdollHelper();
}

ksys::act::BaseProc::InitResult CombatActor::init_() {
    return createInitialWeapons() ? InitResult::Ok : InitResult::Failed;
}

void CombatActor::onEnterCalcInit() {
    DynamicActor::onEnterCalcInit();
}

void CombatActor::onDeleteRequested_(DeleteReason reason) {
    DynamicActor::onDeleteRequested_(reason);
    const bool x = sub_71011CBC28();
    auto* weapons = getWeapons();
    if (x)
        weapons->onHolderDeleteRequested(this);
    else
        weapons->deleteWeapons(DeleteReason::_0);
}

bool CombatActor::createInitialWeapons() {
    return true;
}

void CombatActor::updateWeaponDamageCopyInfo() {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = getEquippedWeapon(i);
        if (weapon && hasAttackInfo(weapon)) {
            copyActorAtkAttackInfos(this, weapon);
            return;
        }
    }
}

bool CombatActor::hasAnyWeaponAttackInfo() {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = getEquippedWeapon(i);
        if (weapon && weapon->hasAttackInfoMaybe())
            return true;
    }
    return false;
}

bool CombatActor::isAnyWeaponGuarding() {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = getEquippedWeapon(i);
        if (weapon && weapon->isGuardMaybe())
            return true;
    }
    return false;
}

bool CombatActor::isAnyWeaponGuardJust() {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = getEquippedWeapon(i);
        if (weapon && weapon->isGuardJustMaybe())
            return true;
    }
    return false;
}

bool CombatActor::isEquippedWeaponPreparedMaybe(s32 idx) {
    auto* weapons = getWeapons();
    if (idx >= 0) {
        auto* weapon = sead::DynamicCast<Weapon>(weapons->getEquippedWeapon(idx));
        return weapon && weapon->isArrowLoadingOrNocked();
    }

    const s32 num = weapons->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = getEquippedWeapon(i);
        if (weapon && !weapon->isArrowLoadingOrNocked())
            return false;
    }
    return true;
}

bool CombatActor::isGuard() {
    if (!hasShieldInWeaponSlots() || !mASList)
        return false;
    return mASList->checkEventOnAnySlot(0xe, nullptr, &ksys::as::ASPlayer::checkHoldEvent, true);
}

bool CombatActor::hasShieldInWeaponSlots() {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        ksys::act::ActorLinkConstDataAccess weapon;
        getWeapons()->acquireWeapon(i, &weapon);
        if (Weapon::isShield(weapon))
            return true;
    }
    return false;
}

bool CombatActor::isGuardJust() {
    return isGuard() && mActorFlags2.isOn(ActorFlag2::_10000000);
}

bool CombatActor::equipWeapon(s32 idx, ksys::act::WeaponBase* weapon, bool a3, bool a4) {
    return getWeapons()->equipWeapon(idx, weapon, a3, a4);
}

void CombatActor::resetEquippedWeaponLink(s32 idx) {
    getWeapons()->resetWeaponLink(idx);
}

bool CombatActor::dropWeapon(s32 idx, const sead::Vector3f& velocity, bool a3, bool a4,
                             ksys::act::WeaponDropOption* option, bool a6) {
    return getWeapons()->dropWeapon(idx, velocity, a3, a4, option, a6);
}

// NON_MATCHING: different code for updating the return value
bool CombatActor::dropWatchmanEquipWeapons(const sead::Vector3f& velocity) {
    bool failed = false;
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(
            getWeapons()->getSlot(i).link.getProc(nullptr, nullptr));
        if (!weapon)
            continue;

        if (ksys::act::hasTag(weapon, ksys::act::tags::WatchmanEquip) && !failed)
            failed = !getWeapons()->dropWeapon(i, velocity, false, false, nullptr, false);
    }
    return failed;
}

bool CombatActor::dropAllWeapons(const sead::Vector3f& velocity, bool a2, bool a3,
                                 ksys::act::WeaponDropOption* option, bool a5) {
    return getWeapons()->dropAllWeapons(velocity, a2, a3, option, a5);
}

bool CombatActor::dropAllWeaponsAtPos(const sead::Vector3f& velocity, const sead::Vector3f& a2,
                                      bool a3, bool a4, ksys::act::WeaponDropOption* option,
                                      bool a6) {
    return getWeapons()->dropAllWeaponsAtPos(velocity, a2, a3, a4, option, a6);
}

bool CombatActor::requestPorchDrop(s32 idx, const sead::Vector3f& pos, void* a3) {
    return getWeapons()->requestPorchDrop(idx, pos, a3);
}

void CombatActor::releaseWeapon(s32 idx) {
    getWeapons()->releaseWeapon(idx);
}

f32 CombatActor::getEquippedWeaponLength(s32 idx) {
    auto* weapon = getEquippedWeapon(idx);
    return weapon ? weapon->getWeaponLength() : 0.0f;
}

f32 CombatActor::getEquippedWeaponJustAvoidAcceptRange(s32 idx) {
    auto* weapon = getEquippedWeapon(idx);
    return weapon ? weapon->getJustAvoidAcceptRange(false) : 0.0f;
}

void CombatActor::requestEquippedWeaponAction(s32 idx, const WeaponActionRequest& request) {
    if (auto* weapon = getEquippedWeapon(idx))
        weapon->setActionRequest(request);
}

void CombatActor::setEquippedWeaponAttackRequest(s32 idx, const WeaponAttackRequest& request) {
    if (auto* weapon = getEquippedWeapon(idx))
        weapon->setAttackRequest(request);
}

bool CombatActor::hasNoEquippedWeapon() {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = getEquippedWeapon(i);
        if (weapon)
            return false;
    }
    return true;
}

bool CombatActor::hasWeaponDreadedByActorMaybe(ksys::act::Actor* actor) {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        if (getWeapons()->getSlot(i).is_holstered)
            continue;
        auto* weapon = getEquippedWeapon(i);
        if (!weapon)
            continue;
        if (weapon->isDreadActorMaybe(actor))
            return true;
    }
    return false;
}

bool CombatActor::hasWatchmanEquipWeapon() {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(
            getWeapons()->getSlot(i).link.getProc(nullptr, nullptr));
        if (!weapon)
            continue;
        if (ksys::act::hasTag(weapon, ksys::act::tags::WatchmanEquip))
            return true;
    }
    return false;
}

bool CombatActor::startPreparingForPreDelete_() {
    return DynamicActor::startPreparingForPreDelete_();
}

void CombatActor::calcDamage() {
    auto* damage_mgr = sead::DynamicCast<DamageMgr>(getDamageMgr());
    if (!damage_mgr)
        return;

    s32 guard_power = 0;
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = getEquippedWeapon(i);
        if (weapon && weapon->getType() == WeaponType::Shield)
            guard_power = sead::Mathi::max(guard_power, weapon->getShieldGuardPower());
    }
    damage_mgr->setShieldGuardPower(guard_power);

    damage_mgr->applyDamage(*getLife());
    if (s32(damage_mgr->getDamage()) > 0) {
        if (auto* drop_data = sead::DynamicCast<DropData>(getDropData()))
            drop_data->setFlagsFromDamage(damage_mgr, true);
    }
}

void CombatActor::setDefenceAddLevel(s32 level) {
    if (auto* damage_mgr = sead::DynamicCast<DamageMgr>(getDamageMgr()))
        damage_mgr->setDefenceAddLevel(level);
}

void CombatActor::setReduceAncientEnemyDamage(f32 value) {
    if (auto* damage_mgr = sead::DynamicCast<DamageMgr>(getDamageMgr()))
        damage_mgr->setReduceAncientEnemyDamage(value);
}

void CombatActor::setResistThunder(f32 value) {
    if (auto* damage_mgr = sead::DynamicCast<DamageMgr>(getDamageMgr()))
        damage_mgr->setResistThunder(value);
}

s32 CombatActor::getBaseAtkPower() {
    return getEnemyPower(this);
}

bool CombatActor::isStruckByLightning() {
    return DynamicActor::isStruckByLightning() || mWeapons.isStruckByLightning();
}

void CombatActor::forwardEventJoinRequest(void* arg) {
    mWeapons.forwardEventJoinRequest(arg);
}

void CombatActor::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    DynamicActor::preCalcBegin(setter);
    dropBrokenWeapons();
}

void CombatActor::updateASKeys() {
    auto* as_list = mASList;
    auto* weapon = getEquippedWeapon(0);
    const bool is_holstered = getWeapons()->getSlot(0).is_holstered;
    if (is_holstered || !weapon)
        as_list->goLimpFromHeadShotMaybe(0x2c, "", 0);
    else
        as_list->goLimpFromHeadShotMaybe(0x2c, weapon->getProfile(), 0);

    const s32 shield_idx = ai::findShieldSlotIndex(this);
    as_list->x_2(0x42, 0x1e, shield_idx >= 0 && !getWeapons()->getSlot(shield_idx).is_holstered, 0);
}

void CombatActor::preCalc() {
    DynamicActor::preCalc();
    if (auto* chemical = getChemicalStuff()) {
        if (isGuard())
            chemical->sub_7100D91158(true);
        else
            chemical->sub_7100D91158(false);
    }
}

// NON_MATCHING: the original only compares the damage type once
void CombatActor::postSensorCalc() {
    DynamicActor::postSensorCalc();

    if (auto* damage_mgr = sead::DynamicCast<DamageMgr>(getDamageMgr())) {
        const s32 type = damage_mgr->getField54();
        u8 element = 3;
        switch (type) {
        case 9:
        case 10:
        case 11:
            element = 2;
            break;
        case 12:
            element = 1;
            break;
        }

        if (element != 3) {
            if (!damage_mgr->checkDamageFlags(10)) {
                applyShieldOrSelfChemicalToActor(this, damage_mgr->getDamageSourceProcLink(),
                                                 damage_mgr->getDamageRigidBody(), element,
                                                 damage_mgr->getAttackChemicalLinkIndexMaybe());
            }
        } else if (type != -1 && type != 13 && !damage_mgr->checkDamageFlags(10) &&
                   (isHitImpactForceDamageTypeMaybe(type) || (type >= 1 && type <= 5) ||
                    type == 18)) {
            applyOwnChemicalToActor(this, damage_mgr->getDamageSourceProcLink(),
                                    damage_mgr->getDamageRigidBody(), element,
                                    damage_mgr->getAttackChemicalLinkIndexMaybe());
        }
    }

    updateWeaponsDamage();
}

void CombatActor::updateWeaponsDamage() {
    const s32 num = getWeapons()->getNumSlots();
    ksys::act::ActorLinkConstDataAccess weapon;
    for (s32 i = 0; i < num; ++i) {
        if (getWeapons()->acquireWeapon(i, &weapon))
            Weapon::updateDamage(weapon, this, nullptr);
    }
    updateWeaponDamageCopyInfo();
    if (auto* weapons = getWeapons())
        weapons->updateWeaponLife();
}

bool CombatActor::isAlreadyHitOrLinkedActorBody(ksys::phys::RigidBody* body) {
    auto* atk = sead::DynamicCast<ActorAtk>(getAtk());
    if (!atk)
        return false;

    auto* user_tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(body->getUserTag());
    if (!user_tag)
        return false;

    return atk->hasHitHistoryActor(user_tag->getActor(nullptr, nullptr));
}

bool CombatActor::getArrowName(sead::BufferedSafeString* name) {
    return false;
}

void CombatActor::setIgnoreChemicalElements(bool ignore) {
    DynamicActor::setIgnoreChemicalElements(ignore);
    getWeapons()->setIgnoreChemicalElements(ignore);
}

void CombatActor::clearElementState(s32 type) {
    if (auto* status = getElementState())
        status->endStatus(type);
}

void CombatActor::clearAllElementStates() {
    if (auto* status = getElementState()) {
        for (s32 i = 0; i < DamageStatus::NumStatusTypes; ++i)
            status->endStatus(i);
    }
}

bool CombatActor::hasElementState(s32 type) {
    auto* status = getElementState();
    return status ? status->hasStatus(type) : false;
}

bool CombatActor::hasAnyElementState(u32 mask) {
    auto* status = getElementState();
    return status ? status->hasAnyStatus(mask) : false;
}

f32 CombatActor::getIceBreakDamageRatio() {
    auto* status = sead::DynamicCast<CommonDamageStatus>(getElementState());
    return status ? status->getIceBreakDamageRatio() : 1.0f;
}

bool CombatActor::isIceBreakableByAtk() {
    auto* status = sead::DynamicCast<CommonDamageStatus>(getElementState());
    return status ? status->isIceBreakableByAtk() : false;
}

bool CombatActor::isElecCancelableByAtk() {
    auto* status = sead::DynamicCast<CommonDamageStatus>(getElementState());
    return status ? status->isElecCancelableByAtk() : false;
}

void CombatActor::fixupLinkedActorArray(sead::PtrArray<ksys::act::Actor>* actors) {
    s32 idx = -1;
    for (s32 i = 0; i < actors->size(); ++i) {
        if (actors->at(i) == this) {
            idx = i;
            break;
        }
    }
    if (idx < 0)
        return;

    const s32 new_idx = mWeapons.fixupLinkedActorArray(actors);
    if (idx > new_idx && u32(actors->size()) > u32(idx) && u32(actors->size()) > u32(new_idx))
        actors->swap(new_idx, idx);
}

bool CombatActor::handleActorMessage(const ksys::Message* message) {
    if (DynamicActor::handleActorMessage(message))
        return true;

    auto* status = getElementState();
    return status && status->receiveMessage(*message);
}

bool CombatActor::isCombatActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return sead::IsDerivedFrom<CombatActor>(accessor.getActor());
}

f32 CombatActor::getGuardableAngle(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = sead::DynamicCast<CombatActor>(accessor.getActor());
    return actor ? actor->getGuardableAngle() : sead::Mathf::deg2rad(100);
}

bool CombatActor::isGuard(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = sead::DynamicCast<CombatActor>(accessor.getActor());
    if (!actor)
        return false;

    accessor.debugLog(0, "isGuard");
    return actor->isGuard();
}

bool CombatActor::isGuardJust(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = sead::DynamicCast<CombatActor>(accessor.getActor());
    if (!actor)
        return false;

    accessor.debugLog(0, "isGuardJust");
    return actor->isGuardJust();
}

s32 CombatActor::getMirrorLevel(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = sead::DynamicCast<CombatActor>(accessor.getActor());
    if (!actor)
        return 0;

    accessor.debugLog(0, "getMirrorLevel");
    s32 level = 0;
    const s32 num = actor->getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        ksys::act::ActorLinkConstDataAccess weapon;
        actor->getWeapons()->acquireWeapon(i, &weapon);
        const s32 weapon_level = Weapon::getShieldMirrorLevel(weapon);
        if (Weapon::isShield(weapon) && weapon_level > level)
            level = weapon_level;
    }
    return level;
}

bool CombatActor::hasWeaponDreadedByActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                               ksys::act::Actor* actor) {
    auto* combat_actor = sead::DynamicCast<CombatActor>(accessor.getActor());
    return combat_actor && combat_actor->hasWeaponDreadedByActorMaybe(actor);
}

s32 CombatActor::getNumWeaponSlots(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = sead::DynamicCast<CombatActor>(accessor.getActor());
    return actor ? actor->getWeapons()->getNumSlots() : 0;
}

bool CombatActor::getWeapon(const ksys::act::ActorLinkConstDataAccess& accessor,
                            ksys::act::ActorLinkConstDataAccess* weapon, s32 idx) {
    auto* actor = sead::DynamicCast<CombatActor>(accessor.getActor());
    if (!actor)
        return false;
    return actor->getWeapons()->acquireWeapon(idx, weapon);
}

bool CombatActor::isWeaponHolstered(const ksys::act::ActorLinkConstDataAccess& accessor, s32 idx) {
    auto* actor = sead::DynamicCast<CombatActor>(accessor.getActor());
    return actor ? actor->getWeapons()->getSlot(idx).is_holstered : false;
}

f32 CombatActor::getGuardableAngle() {
    return sead::Mathf::deg2rad(100);
}

void CombatActor::dropBrokenWeapons() {
    const s32 num = getWeapons()->getNumSlots();
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = getEquippedWeapon(i);
        if (weapon && *weapon->getLife() <= 0)
            getWeapons()->dropWeapon(i, sead::Vector3f::zero, false, false, nullptr, false);
    }
}

}  // namespace uking::act
