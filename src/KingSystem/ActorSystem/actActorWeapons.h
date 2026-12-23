#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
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

    s32 getNumSlots() const { return mSlots.size(); }
    Slot& getSlot(s32 idx) { return mSlots[idx]; }

private:
    sead::SafeArray<Slot, 6> mSlots;
    Actor* mActor;
};
KSYS_CHECK_SIZE_NX150(ActorWeapons, 0xa0);

}  // namespace ksys::act
