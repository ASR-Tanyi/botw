#include "Game/Actor/Damage/actSiteBossDamageStatus.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::act {

bool SiteBossDamageStatus::init() {
    return true;
}

void SiteBossDamageStatus::reset() {
    stopElectricShockEffect();
}

void SiteBossDamageStatus::stopElectricShockEffect() {
    if (mElectricHandles.isActive())
        mElectricHandles.fade();
}

void SiteBossDamageStatus::updateStatus() {
    if (mGerudoHeroReceiver.isReceived()) {
        applyGerudoHeroElectricShock();
        mGerudoHeroReceiver.reset();
    }
}

void SiteBossDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

bool SiteBossDamageStatus::receiveMessage(const ksys::Message& message) {
    return mGerudoHeroReceiver.receive(message);
}

void SiteBossDamageStatus::applyGerudoHeroElectricShock() {
    if (!isGerudoHeroAffect() || mIsDisabled)
        return;

    const s32 amount = getGerudoHeroDamage();
    StatusDamage damage;
    damage.status = Electric;
    damage.damage = amount;
    damage.attack_attr = 4;
    damage.flags = 0x180;
    requestDamage(damage);

    if (auto* boss = sead::DynamicCast<SiteBoss>(mActor))
        boss->onGerudoHeroElectricShock();

    if (!mElectricHandles.isActive()) {
        ksys::xlink::xlinkSearchAndEmit(mActor, "ElectricShock", ksys::xlink::LinkType::Both,
                                        &mElectricHandles);
    }
}

}  // namespace uking::act
