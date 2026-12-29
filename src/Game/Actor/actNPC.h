#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNpcShopData.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actPartsActorList.h"

namespace uking::act {

// TODO: incomplete
class NPCBase : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(NPCBase, ksys::act::Actor)
public:
    explicit NPCBase(const CreateArg& arg);
    ~NPCBase() override;

    // FIXME: type
    void* getTravelerRouteMover() const { return mTravelerRouteMover; }
    const sead::SafeString& get9d8() const { return _9d8; }
    s32 get_c74() const { return _c74; }

protected:
    /* 0x840 */ void* mTravelerRouteMover = nullptr;
    /* 0x848 */ u8 _848[0x9d8 - 0x848];
    /* 0x9d8 */ sead::SafeString _9d8;
    /* 0x9e8 */ u8 _9e8[0xc74 - 0x9e8];
    /* 0xc74 */ s32 _c74;
};
KSYS_CHECK_SIZE_NX150(NPCBase, 0xc78);

// TODO: incomplete
class NPC : public NPCBase {
    SEAD_RTTI_OVERRIDE(NPC, NPCBase)
public:
    explicit NPC(const CreateArg& arg);
    ~NPC() override;

    bool dropWeapon(s32 idx, const sead::Vector3f& velocity, bool a3, bool a4,
                    ksys::act::WeaponDropOption* option, bool a6);
    bool dropAllWeapons(const sead::Vector3f& velocity, bool a2, bool a3,
                        ksys::act::WeaponDropOption* option, bool a5);
    void requestEquippedWeaponAction(s32 idx, const WeaponActionRequest& request);
    void setEquippedWeaponAttackRequest(s32 idx, const WeaponAttackRequest& request);

    // 0x0000007100022aa4
    bool canGuardWithShield();
    // 0x0000007100022b54
    bool isHoldingShield();
    // 0x0000007100022ed8
    static bool isConfrontAIMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isFlagBit2000Set(const ksys::act::ActorLinkConstDataAccess& accessor);

    ksys::act::ActorWeapons* getWeapons() override { return &mWeapons; }
    ksys::act::PartsActorList* getPartsActorList() override { return &mPartsActorList; }

    virtual bool equipWeapon(s32 idx, ksys::act::WeaponBase* weapon, bool a3, bool a4);
    // FIXME: parameters
    virtual void calcDamage();

    NpcShopData& getShopData() { return mShopData; }
    NoticedActorLinks& getNoticedActorLinks() { return mNoticedActorLinks; }
    const sead::BitFlag32& getFlags() const { return mFlags; }
    void setFlag(u32 flag, bool on) {
        mFlags = on ? mFlags.getDirect() | flag : mFlags.getDirect() & ~flag;
    }

protected:
    /* 0x0c78 */ u8 _c78[0xd00 - 0xc78];
    /* 0x0d00 */ ksys::act::ActorWeapons mWeapons;
    /* 0x0da0 */ u8 _da0[0xe90 - 0xda0];
    /* 0x0e90 */ NoticedActorLinks mNoticedActorLinks;
    /* 0x0f28 */ u8 _f28[0xf88 - 0xf28];
    /* 0x0f88 */ NpcShopData mShopData;
    /* 0x0fa8 */ ksys::act::PartsActorList mPartsActorList;
    /* 0x0fc8 */ u8 _fc8[0xfe8 - 0xfc8];
    /* 0x0fe8 */ sead::BitFlag32 mFlags;
    /* 0x0fec */ u8 _fec[0x1200 - 0xfec];
};
KSYS_CHECK_SIZE_NX150(NPC, 0x1200);

}  // namespace uking::act
