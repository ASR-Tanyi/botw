#include "Game/Actor/Damage/actLastBossDamageStatus.h"
#include "Game/Actor/actLastBoss.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::act {

bool LastBossDamageStatus::init() {
    return true;
}

void LastBossDamageStatus::reset() {
    stopElectricShockEffect();
}

void LastBossDamageStatus::stopElectricShockEffect() {
    if (mElectricHandles.isActive())
        mElectricHandles.fade();
}

void LastBossDamageStatus::updateStatus() {
    if (mGerudoHeroReceiver.isReceived()) {
        applyGerudoHeroElectricShock();
        mGerudoHeroReceiver.reset();
    }
}

void LastBossDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

bool LastBossDamageStatus::receiveMessage(const ksys::Message& message) {
    return mGerudoHeroReceiver.receive(message);
}

void LastBossDamageStatus::applyGerudoHeroElectricShock() {
    if (!isGerudoHeroAffect() || mIsDisabled)
        return;

    const s32 amount = getGerudoHeroDamage();
    StatusDamage damage;
    damage.status = Electric;
    damage.damage = amount;
    damage.attack_attr = 4;
    damage.flags = 0x80;
    requestDamage(damage);

    if (auto* boss = sead::DynamicCast<LastBoss>(mActor))
        boss->onGerudoHeroElectricShock();

    if (!mElectricHandles.isActive()) {
        ksys::xlink::xlinkSearchAndEmit(mActor, "ElectricShock", ksys::xlink::LinkType::Both,
                                        &mElectricHandles);
    }
}

}  // namespace uking::act
