#include "Game/Actor/Damage/actDamageMgrSword.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWeaponCommon.h"

namespace uking::act {

DamageMgrSword::DamageMgrSword(ksys::act::Actor* actor)
    : DamageMgrWeapon(actor), mLifeDamage(WeaponModifierInfo::getLifeMultiplier()) {}

void DamageMgrSword::resetDamage() {
    DamageManagerBase::resetDamage();
    resetDamageInfo();
    const auto* param = mActor->getParam()->getRes().mGParamList->getWeaponCommon();
    bool is_blunt = false;
    if (param)
        is_blunt = param->mIsBlunt.ref();
    mDamageLevelMaybe = is_blunt;
}

void DamageMgrSword::setLifeDamage(f32 scale) {
    mLifeDamage = WeaponModifierInfo::getLifeMultiplier() * scale;
}

void DamageMgrSword::calcDamage() {
    u32 req_damage = 0;
    u32 req_f48 = 0;
    u32 req_f50 = -1;
    u32 req_f54 = -1;
    u32 req_min_damage = 0;
    if (mIsOwnedByPlayer)
        handleDamageForPlayer(&req_damage, &req_f48, &req_min_damage, &req_f50, &req_f54);

    resetDamageInfo();
    if (mField_34)
        return;

    s32 damage = 0;
    s32 f48 = 0;
    s32 min_damage = 0;
    s32 f54 = -1;
    s32 f50 = -1;
    s32 f40 = 0;
    if (mIsOwnedByPlayer && calcWeaponDamage(&damage, &f48, &min_damage, &f50, &f54, &f40)) {
        callDamageCallbacks(0, reinterpret_cast<u32*>(&damage), &f48,
                            reinterpret_cast<u32*>(&min_damage), reinterpret_cast<u32*>(&f50),
                            reinterpret_cast<u32*>(&f54), nullptr);
        if (addDamage(1, damage, f48, min_damage, f50, f54, f40))
            mDamageType = 1;
    }

    auto* chemical = mActor->getChemicalStuff();
    if (chemical && chemical->getC0() == 3) {
        const s32* life = mActor->getLife();
        damage = life ? *life : 1;
        f48 = 0;
        min_damage = 0;
        f50 = 9;
        f54 = 30;
        f40 = 1;
        if (addDamage(2, damage, f48, min_damage, f50, f54, f40))
            mDamageType = 2;
    }

    if (addDamage(3, req_damage, req_f48, req_min_damage, req_f50, req_f54, 1))
        mDamageType = 3;

    if (isOneHitBreakMaybe() && mDamage >= 1) {
        const s32* life = mActor->getLife();
        mDamage = life ? *life : 1;
    }

    callDamageCallbacks(1, reinterpret_cast<u32*>(&mDamage), &mField_48,
                        reinterpret_cast<u32*>(&mMinDmg), reinterpret_cast<u32*>(&mField_50),
                        reinterpret_cast<u32*>(&mField_54), nullptr);
}

bool DamageMgrSword::calcWeaponDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                      s32* f40) {
    auto* weapon = sead::DynamicCast<Weapon>(mActor);
    if (weapon && hasAttackInfo(weapon) && weapon->isThrownMaybe()) {
        auto* info = getAttackInfo(weapon, 0);
        if (!info)
            return false;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->target, &accessor);
        if (!DynamicActor::checkDamageFlag16AtLevel(accessor, mDamageLevelMaybe) &&
            !(info->flags & 1))
            return false;
        if (ksys::act::hasTag(&info->target, 0x51e73965))
            return false;

        if (weapon->isThrowingBreakWeapon() &&
            (ksys::act::isEnemyProfile(&info->target) || ksys::act::isPreyOrSwarm(&info->target))) {
            const s32* life = static_cast<ksys::act::Actor*>(weapon)->getLife();
            *damage = life ? *life : 1;
            *f48 = 0;
            *min_damage = 0;
            *f50 = 5;
            *f54 = 30;
        } else {
            *damage = mLifeDamage;
            *f48 = 0;
            *min_damage = 0;
            *f50 = 5;
            *f54 = 15;
        }
        *f40 = 1;
        return true;
    }

    if (!shouldSubtractLifeOnAttack())
        return false;

    if (weapon && hasAttackInfo(weapon)) {
        if (auto* info = getAttackInfo(weapon, 0)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&info->target, &accessor);
            if (!DynamicActor::checkDamageFlag16AtLevel(accessor, mDamageLevelMaybe) &&
                !(info->flags & 1))
                return false;
            if (ksys::act::hasTag(&info->target, 0x51e73965))
                return false;
        }
    }

    *damage = mLifeDamage;
    *f48 = 0;
    *min_damage = 0;
    *f50 = 5;
    *f54 = 15;
    *f40 = 1;
    return true;
}

bool DamageMgrSword::getDamageDir(sead::Vector3f* dir) {
    if (mDamageType != 1)
        return false;
    auto* info = getAttackInfo(mActor, 0);
    if (!info)
        return false;
    *dir = info->normal;
    return true;
}

const ksys::phys::MaterialMask* DamageMgrSword::getAttackOtherMaterialMask() {
    if (mDamageType != 1)
        return nullptr;
    auto* info = getAttackInfo(mActor, 0);
    if (!info)
        return nullptr;
    return &info->material_a;
}

bool DamageMgrSword::getPosition(sead::Vector3f* pos) {
    if (mDamageType != 1)
        return false;
    auto* info = getAttackInfo(mActor, 0);
    if (!info)
        return false;
    *pos = info->pos;
    return true;
}

bool DamageMgrSword::shouldSubtractLifeOnAttack() {
    return hasAttackInfo(mActor);
}

}  // namespace uking::act
