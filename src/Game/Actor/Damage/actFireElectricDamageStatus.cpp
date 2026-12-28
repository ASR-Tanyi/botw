#include "Game/Actor/Damage/actFireElectricDamageStatus.h"
#include "Game/Actor/actGiantArmor.h"
#include "Game/Actor/actGiantEnemy.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

bool FireElectricDamageStatus::init() {
    return true;
}

void FireElectricDamageStatus::reset() {
    mActiveStatuses.makeAllZero();
}

void FireElectricDamageStatus::updateStatus() {
    if (mGerudoHeroReceiver.isReceived()) {
        applyGerudoHeroElectricShock();
        mGerudoHeroReceiver.reset();
    }

    updateFireDamageAndElectricShock();

    if (!hasAnyStatus(1 << Burn | 1 << Ice | 1 << Electric | 1 << Wet))
        return;

    ksys::Timer::update(&mTimer, -1.0f);
    if (!(mTimer <= 0.0f))
        return;

    if (hasStatus(Burn) && !isAnyGiantArmorBurning())
        endStatus(Burn);
    if (hasStatus(Electric) && !isAnyGiantArmorElectrified())
        endStatus(Electric);
}

inline void FireElectricDamageStatus::startBurn() {
    if (!isBurnable())
        return;

    if (const auto* param = getDamageParam()) {
        StatusDamage damage;
        damage.status = Burn;
        damage.damage = param->mBurnDamage.ref();
        requestDamage(damage);
    }
    mActiveStatuses.setBit(Burn);
}

void FireElectricDamageStatus::updateFireDamageAndElectricShock() {
    if (!hasStatus(Burn) && isAnyGiantArmorBurning())
        startBurn();
    if (!hasStatus(Electric) && isAnyGiantArmorElectrified())
        startElectric();
}

void FireElectricDamageStatus::startStatus(s32 type) {
    switch (type) {
    case Burn:
        if (isBurnable())
            startBurn();
        break;
    case Electric:
        if (isElectricable())
            startElectric();
        break;
    default:
        break;
    }
}

void FireElectricDamageStatus::startElectric() {
    if (!isElectricable())
        return;

    const auto* param = getDamageParam();
    if (param) {
        StatusDamage damage;
        damage.status = Electric;
        damage.damage = param->mElectricDamage.ref();
        requestDamage(damage);
    }
    mTimer = param->mElectricTime.ref();
    if (!mElectricHandles.isActive()) {
        ksys::xlink::xlinkSearchAndEmit(mActor, "ElectricShock", ksys::xlink::LinkType::Both,
                                        &mElectricHandles);
    }
    mActiveStatuses.setBit(Electric);
}

void FireElectricDamageStatus::endStatus(s32 type) {
    if (type == Electric)
        mElectricHandles.fade();
    mActiveStatuses.resetBit(type);
}

void FireElectricDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

bool FireElectricDamageStatus::isAnyGiantArmorBurning() {
    auto* giant = sead::DynamicCast<GiantEnemy>(mActor);
    if (!giant)
        return false;

    for (s32 i = 0; i < GiantEnemy::NumArmors; ++i) {
        auto* armor = sead::DynamicCast<GiantArmor>(
            sead::DynamicCast<ksys::act::Actor>(giant->getArmorLink(i).getProc(nullptr, nullptr)));
        if (armor && armor->isBurning())
            return true;
    }
    return false;
}

bool FireElectricDamageStatus::isAnyGiantArmorElectrified() {
    auto* giant = sead::DynamicCast<GiantEnemy>(mActor);
    if (!giant)
        return false;

    for (s32 i = 0; i < GiantEnemy::NumArmors; ++i) {
        auto* armor = sead::DynamicCast<GiantArmor>(
            sead::DynamicCast<ksys::act::Actor>(giant->getArmorLink(i).getProc(nullptr, nullptr)));
        if (armor && armor->isElectrified())
            return true;
    }
    return false;
}

bool FireElectricDamageStatus::receiveMessage(const ksys::Message& message) {
    return mGerudoHeroReceiver.receive(message);
}

void FireElectricDamageStatus::applyGerudoHeroElectricShock() {
    if (!isGerudoHeroAffect())
        return;

    const s32 time = getGerudoHeroTime();
    const s32 amount = getGerudoHeroDamage();
    if (time <= 0) {
        StatusDamage damage;
        damage.status = Electric;
        damage.damage = amount;
        damage.attack_attr = 4;
        damage.flags = 0x80;
        requestDamage(damage);
    } else {
        if (!mElectricHandles.isActive()) {
            ksys::xlink::xlinkSearchAndEmit(mActor, "ElectricShock", ksys::xlink::LinkType::Both,
                                            &mElectricHandles);
        }
        StatusDamage damage;
        damage.status = Electric;
        damage.damage = amount;
        requestDamage(damage);
        mActiveStatuses.setBit(Electric);
        mTimer = time;
    }
}

}  // namespace uking::act
