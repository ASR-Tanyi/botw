#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::act {

// TODO: incomplete
// TODO: incomplete
class DamageMgr : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgr, DamageManagerBase)
public:
    explicit DamageMgr(ksys::act::Actor* actor);
    ~DamageMgr() override;

    bool checkDamageFlags(s32 flag) override;
    bool checkFlag216(u8 mask) const { return _216.isOn(mask); }

private:
    /* 0x68 */ u8 _68[0x8c - 0x68];
    /* 0x8c */ sead::BitFlag32 mDamageFlags;
    /* 0x90 */ u8 _90[0x216 - 0x90];
    /* 0x216 */ sead::BitFlag8 _216;
};

}  // namespace uking::act
