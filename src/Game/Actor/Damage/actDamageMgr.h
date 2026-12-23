#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::act {

// TODO: incomplete
class DamageMgr : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgr, DamageManagerBase)
public:
    explicit DamageMgr(ksys::act::Actor* actor);
    ~DamageMgr() override;
};

}  // namespace uking::act
