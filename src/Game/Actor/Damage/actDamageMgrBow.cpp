#include "Game/Actor/Damage/actDamageMgrBow.h"
#include "Game/Actor/actWeapon.h"

namespace uking::act {

DamageMgrBow::DamageMgrBow(ksys::act::Actor* actor) : DamageMgrSword(actor) {}

bool DamageMgrBow::getDamageDir(sead::Vector3f* dir) {
    return false;
}

const ksys::phys::MaterialMask* DamageMgrBow::getAttackOtherMaterialMask() {
    return nullptr;
}

bool DamageMgrBow::getPosition(sead::Vector3f* pos) {
    return false;
}

bool DamageMgrBow::shouldSubtractLifeOnAttack() {
    auto* weapon = sead::DynamicCast<Weapon>(mActor);
    return weapon && weapon->hasShotArrowMaybe();
}

}  // namespace uking::act
