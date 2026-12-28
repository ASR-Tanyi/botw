#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace ksys::act {

class OptionalWeapon;
class ActorLinkConstDataAccess;
struct WeaponDropOption;

/// Base class for weapons, shields and bows.
class WeaponBase : public Actor {
    SEAD_RTTI_OVERRIDE(WeaponBase, Actor)
public:
    enum class RequestType : u8 {
        Equip = 0,
        Unequip = 1,
        Drop = 2,
        PickUpMaybe = 3,
        ChangeSlotMaybe = 4,
        None = 0xff,
    };

    struct RequestData {
        /* 0x00 */ BaseProcLink parent_link;
        /* 0x10 */ BaseProcLink optional_weapon_link;
        /* 0x20 */ sead::FixedSafeString<32> hold_node_name;
        /* 0x58 */ sead::FixedSafeString<32> equip_node_name;
        /* 0x90 */ sead::Vector3f drop_velocity{0, 0, 0};
        /* 0x9c */ s32 slot = -1;
        /* 0xa0 */ RequestType type = RequestType::None;
        /* 0xa1 */ bool _e1 = false;
        /* 0xa2 */ bool _e2 = false;
        /* 0xa3 */ bool _e3 = false;
        /* 0xa4 */ bool _e4 = false;
        /* 0xa5 */ bool _e5 = false;
        /* 0xa8 */ sead::Vector3f drop_pos{0, 0, 0};
        /* 0xb4 */ bool is_porch_drop = false;
        /* 0xb5 */ bool is_raw_velocity_throw = false;
        /* 0xb6 */ bool is_drop_at_pos = false;
    };

    struct Request {
        /* 0x00 */ sead::CriticalSection cs;
        /* 0x40 */ RequestData data;
    };
    KSYS_CHECK_SIZE_NX150(Request, 0xf8);

    explicit WeaponBase(const CreateArg& arg);
    ~WeaponBase() override;

    static void setWakeUpState(const ActorLinkConstDataAccess& accessor);
    static void onHolderDeleteRequested(const ActorLinkConstDataAccess& accessor, BaseProc* holder);

    static void requestCreateWeaponActor(const char* actor, const sead::Matrix34f& matrix,
                                         f32 scale, sead::Heap* heap,
                                         ksys::act::BaseProcHandle* handle, s32 life,
                                         ksys::act::InstParamPack* params, s32 task_lane_id);

    bool areExtraActorsReady() const;
    void sub_7100EF91B0(bool a, bool b);
    bool hasCanPullGiantObjectTag() const;

    bool hasNoRequest() const { return mRequest.data.type == RequestType::None; }
    bool isHeldBy(BaseProc* holder) const {
        return !mRequest.data._e1 && mParentLink.hasProcById(holder);
    }
    void setFlag8() { mFlags.set(8); }

    Actor* m31() override { return getParentActor(); }
    Actor* m48() override;
    // TODO
    void initMaybe() override;
    void updatePositionMaybe() override;
    bool m86() override;
    void onMaxPositionExceeded(phys::RigidBody* body) override;

    // FIXME: figure out the remaining names
    virtual Actor* getParentActor() {
        return sead::DynamicCast<Actor>(mParentLink.getProc(nullptr, this));
    }
    virtual bool hasParent() { return mParentLink.hasProc(); }
    virtual bool hasParentActor() { return hasParent(); }
    virtual bool isParentById(BaseProc* proc) { return mParentLink.hasProcById(proc); }
    virtual bool isParent(const BaseProcLink& link) { return mParentLink == link; }
    virtual bool isHeldMaybe() { return false; }
    virtual bool isParentRidingMaybe();
    virtual bool isParentPlayerGrabHoldMaybe() { return false; }
    virtual bool isParentPlayerSquatting() { return false; }
    virtual bool isParentPlayer() { return false; }
    virtual bool isParentNpc() { return false; }
    virtual const sead::SafeString& getPodName() const;
    virtual const sead::SafeString& getQuiverName() const;
    virtual bool hasOptionalWeapon() { return mOptionalWeaponLink.hasProc(); }
    virtual OptionalWeapon* getOptionalWeapon();
    virtual OptionalWeapon* getOptionalWeaponUnchecked();
    virtual const sead::SafeString& getBindNodeName();
    virtual void getEquipRotOffset(sead::Vector3f* offset);
    virtual void getEquipTransOffset(sead::Vector3f* offset);
    virtual void getHoldRotOffset(sead::Vector3f* offset);
    virtual void getHoldTransOffset(sead::Vector3f* offset);
    virtual void m169(sead::Vector3f* offset);
    virtual void m170(sead::Vector3f* offset);
    virtual void m171(sead::Vector3f* offset);
    virtual void m172(sead::Vector3f* offset);
    virtual bool requestEquip(s32 slot, Actor* actor, const char* hold_node, const char* equip_node,
                              bool x, bool y);
    virtual bool requestUnequip();
    virtual bool requestDrop(const sead::Vector3f& velocity, bool a2, bool a3,
                             WeaponDropOption* option, bool a5);
    virtual bool requestDropAtPos(const sead::Vector3f& pos, const sead::Vector3f& velocity,
                                  bool a3, bool a4, WeaponDropOption* option, bool a6);
    virtual bool requestPorchDrop(const sead::Vector3f& pos, void* a2);
    virtual bool requestThrowWithRawVelocity(const sead::Vector3f& velocity);
    virtual void requestPickUpMaybe();
    virtual void requestChangeSlotMaybe(s32 slot, Actor* actor, const char* hold_node,
                                        const char* equip_node);
    virtual void notifyPlayerWeaponBroken() {}
    virtual bool cancelEquipRequestMaybe();
    virtual bool m183() { return false; }
    virtual bool m184() { return false; }
    virtual bool isEquipRequested() { return mRequest.data.type == RequestType::Equip; }
    virtual bool m186() { return mRequest.data._e1; }
    virtual bool m187() { return mRequest.data._e5; }
    virtual bool isUnequipRequested() { return mRequest.data.type == RequestType::Unequip; }
    virtual bool isDropRequested() { return mRequest.data.type == RequestType::Drop; }
    virtual bool isPickUpRequestedMaybe() { return mRequest.data.type == RequestType::PickUpMaybe; }
    virtual bool isChangeSlotRequestedMaybe() {
        return mRequest.data.type == RequestType::ChangeSlotMaybe;
    }
    virtual bool m192() { return mRequest.data._e2; }
    virtual bool m193() { return mRequest.data._e3; }
    virtual bool isUnequipping() { return false; }
    virtual bool isParentGuardianMini() { return false; }
    virtual bool m196(sead::SafeString* name) { return false; }
    virtual bool getBindMyNodeName(sead::SafeString* name) { return false; }
    virtual bool applyEquipRequestMaybe();
    virtual bool m199();
    virtual void detachFromParent();
    virtual bool m201();
    virtual void m202(bool on) { mFlags.change(1, on); }
    virtual bool m203() { return mFlags.isOn(1); }
    virtual bool isActiveEventDemo000To002() { return false; }
    virtual bool m205() { return false; }
    virtual void onPickedUp(bool play_sound) {}
    virtual void onThrown();
    virtual void onReleased();
    virtual void setThrowVelocity(const sead::Vector3f& velocity) {}
    virtual bool m210() { return false; }
    virtual bool isOnGround() { return false; }
    virtual bool isBgGroundHit() { return false; }
    virtual bool isPlayerControlled() { return false; }
    virtual bool hasChemicalEnergyForUse() { return true; }
    virtual void setWakeUpState() {}
    virtual bool isShieldStowedOnPlayer() { return false; }
    virtual bool getParentPlayerEquipNodeName(sead::SafeString* name) { return false; }
    virtual bool isFireGuarding() { return false; }
    virtual bool isMasterSword() { return false; }
    virtual void masterSwordReturnToForest() {}
    virtual phys::RigidBody* getThrowRigidBody() { return nullptr; }
    virtual bool hasNockedArrow() { return false; }
    virtual bool getArrowCount(s32* count) { return false; }
    virtual void getScale(sead::Vector3f* scale) { *scale = sead::Vector3f::ones; }
    virtual bool m225() { return false; }
    virtual bool m226() { return false; }
    virtual bool hasHoldOffsetChanged() { return false; }
    virtual void onHolderDeleteRequested(BaseProc* holder) {}
    // TODO: figure out what the parameter is
    virtual void updateLifeAndSetBrokenFlag(Actor* attacker) {}
    virtual bool isMeleeWeapon() const;
    virtual bool isSmallSword() const;
    virtual bool isLargeSword() const;
    virtual bool isSpear() const;
    virtual bool isShield() const;
    virtual bool isBow() const;
    virtual bool isBoomerang() const { return false; }
    virtual bool isPodRequired(Actor* actor);
    virtual bool isQuiverRequired(Actor* actor);
    virtual bool m239() { return false; }
    virtual void getParentWeaponAffectRotOffsetShield(sead::Vector3f* offset) {}
    virtual void getParentWeaponAffectTransOffsetShield(sead::Vector3f* offset) {}
    virtual void getParentWeaponAffectRotOffsetBow(sead::Vector3f* offset) {}
    virtual void getParentWeaponAffectTransOffsetBow(sead::Vector3f* offset) {}
    virtual void addParentHorseRiderWeaponTransOffsetMaybe(sead::Vector3f* offset) {}
    virtual void getSquatPlayerHoldTransAddOffset(sead::Vector3f* offset) {}
    virtual void getSquatPlayerHoldRotAddOffset(sead::Vector3f* offset) {}
    virtual void getParentArmorAffectTransOffsetShield(sead::Vector3f* offset) {}
    virtual void getParentArmorAffectRotOffsetShield(sead::Vector3f* offset) {}
    virtual void calcPorchDropMtx(sead::Matrix34f* mtx, Actor* actor) {}
    virtual bool shouldKeepChildBulletOnDelete(Actor* child) { return false; }

    BaseProcLink& getParentLink() { return mParentLink; }

protected:
    void onDeleteRequested_(DeleteReason reason) override;
    void onSleepRequested_(SleepWakeReason reason) override;
    void onWakeUpRequested_(SleepWakeReason reason) override;
    void onEnterDelete_() override;
    bool canWakeUp_() override;

    f32 getNpcEquipmentScale(Actor* actor, s32 idx);
    void detachOptionalWeapon();
    void detachRequestedOptionalWeapon();
    // 0x0000007100ee6afc
    void sub_7100EE6AFC();

    /* 0x840 */ Request mRequest;
    /* 0x938 */ BaseProcLink mParentLink;
    /* 0x948 */ BaseProcLink mPrevParentLink;
    /* 0x958 */ BaseProcLink mOptionalWeaponLink;
    /* 0x968 */ sead::FixedSafeString<32> mHoldNodeName;
    /* 0x9a0 */ sead::FixedSafeString<32> mEquipNodeName;
    /* 0x9d8 */ sead::Vector3f _9d8{0, 0, 0};
    /* 0x9e4 */ sead::Vector3f _9e4{0, 0, 0};
    /* 0x9f0 */ s32 mSlot = -1;
    /* 0x9f4 */ sead::BitFlag8 mFlags;
    /* 0x9f8 */ s32 _9f8 = -1;
    /* 0xa00 */ ModelBindInfo mBindInfo;
    /* 0xaa0 */ BaseProcHandle mOptionalWeaponHandle;
    /* 0xab0 */ bool _ab0 = false;
};
KSYS_CHECK_SIZE_NX150(WeaponBase, 0xab8);

}  // namespace ksys::act
