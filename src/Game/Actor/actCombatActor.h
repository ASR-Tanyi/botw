#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

struct WeaponActionRequest;
struct WeaponAttackRequest;

/// An actor that can have weapons.
// TODO: incomplete
class CombatActor : public DynamicActor {
    SEAD_RTTI_OVERRIDE(CombatActor, DynamicActor)
public:
    explicit CombatActor(const CreateArg& arg);
    ~CombatActor() override;

    static bool isCombatActor(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGuard(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isGuardJust(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasWeaponDreadedByActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                             ksys::act::Actor* actor);

    bool dropWeapon(s32 idx, const sead::Vector3f& velocity, bool a3, bool a4,
                    ksys::act::WeaponDropOption* option, bool a6);
    bool dropAllWeapons(const sead::Vector3f& velocity, bool a2, bool a3,
                        ksys::act::WeaponDropOption* option, bool a5);
    // FIXME: figure out the difference
    bool dropAllWeaponsAtPos(const sead::Vector3f& velocity, const sead::Vector3f& a2, bool a3,
                             bool a4, ksys::act::WeaponDropOption* option, bool a6);
    void releaseWeapon(s32 idx);
    bool dropWatchmanEquipWeapons(const sead::Vector3f& velocity);
    void requestEquippedWeaponAction(s32 idx, const WeaponActionRequest& request);
    void setEquippedWeaponAttackRequest(s32 idx, const WeaponAttackRequest& request);

    ksys::act::ActorWeapons* getWeapons() override { return &mWeapons; }

    // FIXME: figure out the remaining return types and parameters
    /// @param idx Weapon slot, or a negative value to check all weapons
    virtual bool isEquippedWeaponPreparedMaybe(s32 idx);
    virtual bool equipWeapon(s32 idx, ksys::act::WeaponBase* weapon, bool a3, bool a4);
    virtual bool getArrowName(sead::BufferedSafeString* name);
    virtual bool isGuard();
    virtual bool isGuardJust();
    virtual s32 getBaseAtkPower();
    virtual bool usesHorseRiderParams();
    virtual bool hasAnyWeaponAttackInfo();
    virtual bool isAnyWeaponGuarding();
    virtual bool isAnyWeaponGuardJust();
    virtual bool hasWatchmanEquipWeapon();
    virtual bool createInitialWeapons();
    virtual void getEquipItemParamName();
    virtual void updateWeaponsDamage();

protected:
    /* 0xb90 */ ksys::act::ActorWeapons mWeapons;
    /* 0xc30 */ f32 _c30 = 100.0;
};
KSYS_CHECK_SIZE_NX150(CombatActor, 0xc38);

}  // namespace uking::act
