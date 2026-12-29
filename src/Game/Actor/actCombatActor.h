#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

class Weapon;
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
    static f32 getGuardableAngle(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// @return the highest mirror level of the equipped shields.
    static s32 getMirrorLevel(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool hasWeaponDreadedByActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                             ksys::act::Actor* actor);
    static s32 getNumWeaponSlots(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool getWeapon(const ksys::act::ActorLinkConstDataAccess& accessor,
                          ksys::act::ActorLinkConstDataAccess* weapon, s32 idx);
    static bool isWeaponHolstered(const ksys::act::ActorLinkConstDataAccess& accessor, s32 idx);

    f32 getGuardableAngle() override;
    bool isAlreadyHitOrLinkedActorBody(ksys::phys::RigidBody* body) override;
    bool isStruckByLightning() override;
    void setIgnoreChemicalElements(bool ignore) override;
    bool receivesStasisDamage() override { return true; }
    void onEnterCalcInit() override;
    void preCalc() override;
    void postSensorCalc() override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    bool handleActorMessage(const ksys::Message* message) override;
    void updateASKeys() override;
    void forwardEventJoinRequest(void* arg) override;
    void fixupLinkedActorArray(sead::PtrArray<ksys::act::Actor>* actors) override;
    void clearElementState(s32 type) override;
    void clearAllElementStates() override;
    bool hasElementState(s32 type) override;
    bool hasAnyElementState(u32 mask) override;
    f32 getIceBreakDamageRatio() override;
    bool isIceBreakableByAtk() override;
    bool isElecCancelableByAtk() override;
    void calcDamage() override;

    bool dropWeapon(s32 idx, const sead::Vector3f& velocity, bool a3, bool a4,
                    ksys::act::WeaponDropOption* option, bool a6);
    bool dropAllWeapons(const sead::Vector3f& velocity, bool a2, bool a3,
                        ksys::act::WeaponDropOption* option, bool a5);
    // FIXME: figure out the difference
    bool dropAllWeaponsAtPos(const sead::Vector3f& velocity, const sead::Vector3f& a2, bool a3,
                             bool a4, ksys::act::WeaponDropOption* option, bool a6);
    bool requestPorchDrop(s32 idx, const sead::Vector3f& pos, void* a3);
    void resetEquippedWeaponLink(s32 idx);
    void releaseWeapon(s32 idx);
    bool dropWatchmanEquipWeapons(const sead::Vector3f& velocity);
    f32 getEquippedWeaponLength(s32 idx);
    f32 getEquippedWeaponJustAvoidAcceptRange(s32 idx);
    bool hasNoEquippedWeapon();
    bool hasShieldInWeaponSlots();
    bool hasWeaponDreadedByActorMaybe(ksys::act::Actor* actor);
    void updateWeaponDamageCopyInfo();
    void setDefenceAddLevel(s32 level);
    void setReduceAncientEnemyDamage(f32 value);
    void setResistThunder(f32 value);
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
    virtual bool usesHorseRiderParams() { return false; }
    virtual bool hasAnyWeaponAttackInfo();
    virtual bool isAnyWeaponGuarding();
    virtual bool isAnyWeaponGuardJust();
    virtual bool hasWatchmanEquipWeapon();
    virtual bool createInitialWeapons();
    virtual const char* getEquipItemParamName() { return nullptr; }
    virtual void updateWeaponsDamage();

protected:
    InitResult init_() override;
    bool startPreparingForPreDelete_() override;
    void onDeleteRequested_(DeleteReason reason) override;
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void preDelete2_(const PreDeleteArg& arg) override;

    void dropBrokenWeapons();
    /// @return null if the weapon is not in the calc state.
    Weapon* getEquippedWeapon(s32 idx);

    /* 0xb90 */ ksys::act::ActorWeapons mWeapons;
    /* 0xc30 */ f32 _c30 = 100.0;
};
KSYS_CHECK_SIZE_NX150(CombatActor, 0xc38);

}  // namespace uking::act
