#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;
class WeaponBase;
struct WeaponDropOption;

/// Weapons (including shields) that are equipped by an actor.
class ActorWeapons {
public:
    struct Slot {
        BaseProcLink link;
        bool is_holstered = false;
    };
    KSYS_CHECK_SIZE_NX150(Slot, 0x18);

    explicit ActorWeapons(Actor* actor);
    ~ActorWeapons();

    // FIXME: figure out names and the remaining parameters
    /// Creates a weapon and puts it into the specified slot.
    virtual bool createAndEquipWeaponMaybe(s32 idx, const char* name, void* a3, bool a4, bool a5);
    virtual bool equipWeapon(s32 idx, WeaponBase* weapon, bool a3, bool a4);
    /// Moves a weapon that is already equipped to another slot.
    virtual bool changeWeaponSlotMaybe(s32 idx, WeaponBase* weapon);
    virtual void updateWeaponLife();

    /// Returns null if the weapon is not in the calc state.
    WeaponBase* getEquippedWeapon(s32 idx);
    bool resetWeaponLink(s32 idx);
    bool dropWeapon(s32 idx, const sead::Vector3f& velocity, bool a3, bool a4,
                    WeaponDropOption* option, bool a6);
    bool dropAllWeapons(const sead::Vector3f& velocity, bool a2, bool a3, WeaponDropOption* option,
                        bool a5);
    bool dropAllWeaponsAtPos(const sead::Vector3f& pos, const sead::Vector3f& velocity, bool a3,
                             bool a4, WeaponDropOption* option, bool a6);
    bool requestPorchDrop(s32 idx, const sead::Vector3f& pos, void* a3);
    bool releaseWeapon(s32 idx);
    /// Resets the link to the specified weapon.
    void resetWeaponLink(BaseProc* weapon);
    void sleepWeapons(BaseProc::SleepWakeReason reason);
    void wakeUpWeapons(BaseProc::SleepWakeReason reason);
    void deleteWeapons(BaseProc::DeleteReason reason);
    void onHolderDeleteRequested(Actor* holder);
    void setIgnoreChemicalElements(bool ignore);
    bool isStruckByLightning();
    void setWakeUpState();
    void forwardEventJoinRequest(void* arg);
    /// @return the lowest index of a weapon in the array, or the size of the array.
    s32 fixupLinkedActorArray(sead::PtrArray<Actor>* actors);

    /// @return whether there is a weapon in the specified slot.
    bool acquireWeapon(s32 idx, ActorLinkConstDataAccess* accessor) {
        auto& link = mSlots[idx].link;
        if (!link.hasProc())
            return false;
        acquireActor(&link, accessor);
        return true;
    }

    s32 getNumSlots() const { return mSlots.size(); }
    Slot& getSlot(s32 idx) { return mSlots[idx]; }

private:
    WeaponBase* getWeaponInSlot(s32 idx);
    s32 findSlot(BaseProc* weapon) const;

    sead::SafeArray<Slot, 6> mSlots;
    Actor* mActor;
};
KSYS_CHECK_SIZE_NX150(ActorWeapons, 0xa0);

}  // namespace ksys::act
