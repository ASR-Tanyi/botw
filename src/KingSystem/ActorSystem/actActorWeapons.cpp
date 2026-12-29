#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"

namespace ksys::act {

ActorWeapons::ActorWeapons(Actor* actor) : mActor(actor) {}

ActorWeapons::~ActorWeapons() = default;

inline WeaponBase* ActorWeapons::getWeaponInSlot(s32 idx) {
    auto* weapon = sead::DynamicCast<WeaponBase>(mSlots[idx].link.getProc(nullptr, nullptr));
    return weapon && weapon->isCalc() ? weapon : nullptr;
}

WeaponBase* ActorWeapons::getEquippedWeapon(s32 idx) {
    return getWeaponInSlot(idx);
}

bool ActorWeapons::createAndEquipWeaponMaybe(s32 idx, const char* name, void* a3, bool a4,
                                             bool a5) {
    auto* weapon = createWeaponND(name, mActor->getMtx(), mActor->getScale().x, a3, a4, a5, -1);
    if (!weapon)
        return false;
    return equipWeapon(idx, weapon, false, false);
}

// NON_MATCHING: the original calculates the address of the slot again to reset the link
bool ActorWeapons::equipWeapon(s32 idx, WeaponBase* weapon, bool a3, bool a4) {
    if (!weapon)
        return false;

    if (!weapon->requestEquip(idx, mActor, getWeaponBoneNameMaybe(mActor, idx).cstr(),
                              getWeaponEquipBoneNameMaybe(mActor, idx).cstr(), a3, a4)) {
        return false;
    }

    if (getWeaponInSlot(idx))
        resetWeaponLink(idx);
    mSlots[idx].link.acquire(weapon, false);

    ActorLinkConstDataAccess accessor(weapon);
    accessor.sub_7100D150E8(mActor);
    return true;
}

// NON_MATCHING: the original calculates the address of the slot again to reset the link
bool ActorWeapons::resetWeaponLink(s32 idx) {
    if (auto* weapon = getWeaponInSlot(idx)) {
        weapon->requestUnequip();
        mSlots[idx].link.reset();
    }
    return true;
}

// NON_MATCHING: the original calculates the address of the slot again to reset the link
bool ActorWeapons::changeWeaponSlotMaybe(s32 idx, WeaponBase* weapon) {
    if (!weapon)
        return false;

    weapon->requestChangeSlotMaybe(idx, mActor, getWeaponBoneNameMaybe(mActor, idx).cstr(),
                                   getWeaponEquipBoneNameMaybe(mActor, idx).cstr());
    if (getWeaponInSlot(idx))
        resetWeaponLink(idx);
    mSlots[idx].link.acquire(weapon, false);

    ActorLinkConstDataAccess accessor(weapon);
    accessor.sub_7100D150E8(mActor);
    return true;
}

// NON_MATCHING: the original calculates the address of the slot again to reset the link
bool ActorWeapons::dropWeapon(s32 idx, const sead::Vector3f& velocity, bool a3, bool a4,
                              WeaponDropOption* option, bool a6) {
    if (auto* weapon = getWeaponInSlot(idx)) {
        weapon->requestDrop(velocity, a3, a4, option, a6);
        mSlots[idx].link.reset();
    }
    return true;
}

bool ActorWeapons::dropAllWeapons(const sead::Vector3f& velocity, bool a2, bool a3,
                                  WeaponDropOption* option, bool a5) {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        if (auto* weapon = getWeaponInSlot(i)) {
            weapon->requestDrop(velocity, a2, a3, option, a5);
            mSlots[i].link.reset();
        }
    }
    return true;
}

bool ActorWeapons::dropAllWeaponsAtPos(const sead::Vector3f& pos, const sead::Vector3f& velocity,
                                       bool a3, bool a4, WeaponDropOption* option, bool a6) {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        if (auto* weapon = getWeaponInSlot(i)) {
            weapon->requestDropAtPos(pos, velocity, a3, a4, option, a6);
            mSlots[i].link.reset();
        }
    }
    return true;
}

// NON_MATCHING: the original calculates the address of the slot again to reset the link
bool ActorWeapons::requestPorchDrop(s32 idx, const sead::Vector3f& pos, void* a3) {
    if (auto* weapon = getWeaponInSlot(idx)) {
        weapon->requestPorchDrop(pos, a3);
        mSlots[idx].link.reset();
    }
    return true;
}

// NON_MATCHING: the original calculates the address of the slot again to reset the link
bool ActorWeapons::releaseWeapon(s32 idx) {
    if (auto* weapon = getWeaponInSlot(idx)) {
        weapon->requestPickUpMaybe();
        mSlots[idx].link.reset();
    }
    return true;
}

void ActorWeapons::updateWeaponLife() {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        auto* weapon = getWeaponInSlot(i);
        if (!weapon || !weapon->hasNoRequest())
            continue;

        auto* actor = mActor;
        if (actor && weapon->isHeldBy(actor)) {
            weapon->updateLifeAndSetBrokenFlag(actor);
            weapon->setFlag8();
        }
    }
}

inline s32 ActorWeapons::findSlot(BaseProc* weapon) const {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        if (mSlots[i].link.hasProcById(weapon))
            return i;
    }
    return -1;
}

void ActorWeapons::resetWeaponLink(BaseProc* weapon) {
    if (!weapon || !BaseProcMgr::instance()->isAccessingProcSafe(mActor, nullptr))
        return;

    const s32 idx = findSlot(weapon);
    if (idx >= 0)
        mSlots[idx].link.reset();
}

void ActorWeapons::sleepWeapons(BaseProc::SleepWakeReason reason) {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        ActorLinkConstDataAccess weapon;
        acquireActor(&mSlots[i].link, &weapon);
        weapon.sleep(reason);
    }
}

void ActorWeapons::wakeUpWeapons(BaseProc::SleepWakeReason reason) {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        ActorLinkConstDataAccess weapon;
        acquireActor(&mSlots[i].link, &weapon);
        weapon.wakeUp(reason);
    }
}

void ActorWeapons::deleteWeapons(BaseProc::DeleteReason reason) {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        ActorLinkConstDataAccess weapon;
        acquireActor(&mSlots[i].link, &weapon);
        if (!weapon.isDoNotDeleteFlagSet())
            weapon.deleteLater(reason);
    }
}

void ActorWeapons::onHolderDeleteRequested(Actor* holder) {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        ActorLinkConstDataAccess weapon;
        acquireActor(&mSlots[i].link, &weapon);
        if (!weapon.isDoNotDeleteFlagSet())
            WeaponBase::onHolderDeleteRequested(weapon, holder);
    }
}

void ActorWeapons::setIgnoreChemicalElements(bool ignore) {
    for (auto& slot : mSlots) {
        auto* weapon = sead::DynamicCast<WeaponBase>(slot.link.getProc(nullptr, nullptr));
        if (weapon)
            weapon->setIgnoreChemicalElements(ignore);
    }
}

bool ActorWeapons::isStruckByLightning() {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        ActorLinkConstDataAccess weapon;
        acquireActor(&mSlots[i].link, &weapon);
        if (act::isStruckByLightning(weapon))
            return true;
    }
    return false;
}

void ActorWeapons::setWakeUpState() {
    for (s32 i = 0; i < mSlots.size(); ++i) {
        ActorLinkConstDataAccess weapon;
        acquireActor(&mSlots[i].link, &weapon);
        WeaponBase::setWakeUpState(weapon);
    }
}

void ActorWeapons::forwardEventJoinRequest(void* arg) {
    for (auto& slot : mSlots) {
        auto* weapon = sead::DynamicCast<WeaponBase>(slot.link.getProc(nullptr, nullptr));
        if (weapon)
            weapon->x_17(arg);
    }
}

s32 ActorWeapons::fixupLinkedActorArray(sead::PtrArray<Actor>* actors) {
    const s32 num = actors->size();
    s32 idx = num;
    for (s32 i = 0; i < num; ++i) {
        auto* weapon = sead::DynamicCast<WeaponBase>(actors->at(i));
        if (!weapon)
            continue;

        for (s32 j = 0; j < mSlots.size(); ++j) {
            if (mSlots[j].link.hasProcById(weapon) && idx > i)
                idx = i;
        }
    }
    return idx;
}

}  // namespace ksys::act
