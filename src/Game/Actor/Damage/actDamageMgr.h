#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::act {

// TODO: incomplete
class DamageMgr : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgr, DamageManagerBase)
public:
    explicit DamageMgr(ksys::act::Actor* actor);
    ~DamageMgr() override;

    bool checkDamageFlags(s32 flag) override;

private:
    /* 0x68 */ u8 _68[0x8c - 0x68];
    /* 0x8c */ sead::BitFlag32 mDamageFlags;
};

}  // namespace uking::act
