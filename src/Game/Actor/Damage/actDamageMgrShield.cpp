#include "Game/Actor/Damage/actDamageMgrShield.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectShield.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

DamageMgrShield::DamageMgrShield(ksys::act::Actor* actor)
    : DamageMgrWeapon(actor), mLifeDamage(WeaponModifierInfo::getLifeMultiplier()) {}

DamageMgrShield::~DamageMgrShield() = default;

void DamageMgrShield::setLifeDamage(f32 scale) {
    mLifeDamage = WeaponModifierInfo::getLifeMultiplier() * scale;
}

void DamageMgrShield::calcDamage() {
    u32 req_damage = 0;
    u32 req_f48 = 0;
    u32 req_f50 = -1;
    u32 req_f54 = -1;
    u32 req_min_damage = 0;
    if (mIsOwnedByPlayer)
        handleDamageForPlayer(&req_damage, &req_f48, &req_min_damage, &req_f50, &req_f54);

    _74 = false;
    resetDamageInfo();

    s32 damage = 0;
    s32 f48 = 0;
    s32 min_damage = 0;
    s32 f54 = -1;
    s32 f50 = -1;
    s32 f40 = 0;
    if (mField_34)
        return;

    if (mIsOwnedByPlayer && calcSurfDamage(&damage, &f48, &min_damage, &f50, &f54, &f40)) {
        if (addDamage(2, damage, f48, min_damage, f50, f54, f40))
            mDamageType = 2;
    }

    if (calcGuardDamage(&damage, &f48, &min_damage, &f50, &f54, &f40)) {
        if (addDamage(3, damage, f48, min_damage, f50, f54, f40))
            mDamageType = 3;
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
        if (addDamage(1, damage, f48, min_damage, f50, f54, f40))
            mDamageType = 1;
    }

    if (addDamage(4, req_damage, req_f48, req_min_damage, req_f50, req_f54, 1)) {
        _74 = true;
        mDamageType = 4;
    }

    callDamageCallbacks(0, reinterpret_cast<u32*>(&mDamage), &mField_48,
                        reinterpret_cast<u32*>(&mMinDmg), reinterpret_cast<u32*>(&mField_50),
                        reinterpret_cast<u32*>(&mField_54), nullptr);
}

bool DamageMgrShield::calcSurfDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                     s32* f40) {
    auto* weapon = sead::DynamicCast<Weapon>(mActor);
    if (!weapon || !weapon->isParentPlayer())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&weapon->getParentLink(), &accessor);

    if (!PlayerBase::isShieldRideOnGround(accessor)) {
        ksys::Timer::update(&mLandingTimer, 1.0f);
        return false;
    }

    const f32 rate = weapon->getParam()->getRes().mGParamList->getShield()->mRideBreakRatio.ref();
    s32 landing_damage = 0;
    if (mLandingTimer > get10()) {
        const s32 life_damage = mLifeDamage;
        mLandingTimer = 0.0f;
        landing_damage = rate * (DamageInfoMgr::getShieldRideHitBaseDamage() * life_damage);
    }

    if (PlayerBase::isNoShieldDamageFloor(accessor))
        return false;

    if (accessor.getVelocity().length() > 0.03f) {
        const s32 base_frame = DamageInfoMgr::getShieldRideBaseFrame();
        if (base_frame == 0)
            return false;
        ksys::Timer::update(&mSurfTimer, rate);
        if (mSurfTimer > base_frame) {
            const s32 num = mSurfTimer / base_frame;
            mSurfTimer -= base_frame;
            if (num >= 1) {
                *damage = landing_damage + mLifeDamage * num;
                *f48 = 0;
                *min_damage = 0;
                *f50 = 5;
                *f54 = 15;
                *f40 = 1;
                return true;
            }
        }
    }

    if (landing_damage >= 1) {
        *damage = landing_damage;
        *f48 = 0;
        *min_damage = 0;
        *f50 = 5;
        *f54 = 15;
        *f40 = 1;
        return true;
    }
    return false;
}

bool DamageMgrShield::calcGuardDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                      s32* f40) {
    auto* weapon = sead::DynamicCast<Weapon>(mActor);
    if (!weapon || !weapon->isParentPlayer() || !hasAttackInfo(weapon))
        return false;

    auto* info = getAttackInfo(weapon, 0);
    if (!info)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->target, &accessor);
    if (!DynamicActor::checkDamageFlag16AtLevel(accessor, 0) && !(info->flags & 1))
        return false;
    if (ksys::act::hasTag(&info->target, 0x51e73965))
        return false;

    *damage = mLifeDamage;
    *f48 = 0;
    *min_damage = 0;
    *f50 = 5;
    *f54 = 15;
    *f40 = 1;
    return true;
}

}  // namespace uking::act
