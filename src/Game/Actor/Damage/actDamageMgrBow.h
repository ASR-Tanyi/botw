#pragma once

#include "Game/Actor/Damage/actDamageMgrSword.h"

namespace uking::act {

class DamageMgrBow : public DamageMgrSword {
    SEAD_RTTI_OVERRIDE(DamageMgrBow, DamageMgrSword)
public:
    explicit DamageMgrBow(ksys::act::Actor* actor);
    ~DamageMgrBow() override = default;

    bool getPosition(sead::Vector3f* pos) override;
    bool getDamageDir(sead::Vector3f* dir) override;
    const ksys::phys::MaterialMask* getAttackOtherMaterialMask() override;
    bool shouldSubtractLifeOnAttack() override;
};
KSYS_CHECK_SIZE_NX150(DamageMgrBow, 0x78);

}  // namespace uking::act
