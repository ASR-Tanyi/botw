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
    virtual bool createAndEquipWeaponMaybe(s32 idx, const char* name, s32 x, bool a4, bool a5);
    virtual bool equipWeapon(s32 idx, WeaponBase* weapon, bool a3, bool a4);
    virtual bool m2(s32 idx, WeaponBase* weapon);
    virtual void m3();

    /// Returns null if the weapon is not in the calc state.
    WeaponBase* getEquippedWeapon(s32 idx);
    bool dropWeapon(s32 idx, const sead::Vector3f& velocity, bool a3, bool a4,
                    WeaponDropOption* option, bool a6);

    // 0x0000007100efc3d4
    bool dropAllWeapons(const sead::Vector3f& velocity, bool a2, bool a3, WeaponDropOption* option,
                        bool a5);
    // 0x0000007100efc4e0
    bool dropAllWeaponsAtPos(const sead::Vector3f& velocity, const sead::Vector3f& a2, bool a3,
                             bool a4, WeaponDropOption* option, bool a6);
    // 0x0000007100efc5f4
    bool requestPorchDrop(s32 idx, const sead::Vector3f& pos, void* a3);
    // 0x0000007100efbfb8
    void resetWeaponLink(s32 idx);
    // 0x0000007100efc6ec
    void releaseWeapon(s32 idx);
    // 0x0000007100efcc20
    void deleteWeapons(bool x);
    // 0x0000007100efcd98
    void deleteWeapons(Actor* actor);
    // 0x0000007100efcf10
    void setIgnoreChemicalElements(bool ignore);
    // 0x0000007100efd1f8
    bool isStruckByLightning();
    // 0x0000007100efd458
    void forwardEventJoinRequest(void* arg);
    /// @return the number of actors that were moved to the start of the array.
    // 0x0000007100efd524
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
    sead::SafeArray<Slot, 6> mSlots;
    Actor* mActor;
};
KSYS_CHECK_SIZE_NX150(ActorWeapons, 0xa0);

}  // namespace ksys::act
