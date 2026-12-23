#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

bool isPlayerDead() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return PlayerBase::isDead(accessor);
}

bool isPlayerDamageOrDeathActionActiveMaybe() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return PlayerBase::isDamageOrDeathActionActiveMaybe(accessor);
}

bool isSlowTimeMaybe() {
    auto* vfr = ksys::VFR::instance();
    if (vfr && vfr->getTimeMultiplier(0) < 1.0f)
        return true;

    auto* info = PlayerInfo::instance();
    if (!info)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return PlayerBase::isSlowStartInterval(accessor);
}

bool isPlayerSlowTimeActive() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return PlayerBase::isSlowTimeActiveMaybe(accessor);
}

const sead::Vector3f& getPlayerPosition() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return sead::Vector3f::zero;
    return info->getPlayerPos();
}

const sead::Matrix34f& getPlayerMtx() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return sead::Matrix34f::ident;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    return accessor.getActorMtx();
}

ksys::act::BaseProcLink& getPlayerLink() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return ksys::act::getDummyBaseProcLink();
    return info->getPlayerLink();
}

bool isActorDeadOrDying(ksys::act::Actor* actor) {
    bool dead = false;

    if (auto* damage_mgr = getDamageManager(actor))
        dead = damage_mgr->getField54() > 27;

    auto* chemical = actor->getChemical();
    if (chemical && chemical->getNumObjects() >= 0)
        dead |= chemical->isBurntOutMaybe();

    if (actor->getProfile() != "CapturedActor" || actor->getDropData()) {
        const s32* life = actor->getLife();
        dead |= life && *life <= 0;
    }

    dead |= actor->isFadeOutDeleting();
    return dead;
}

DamageManagerBase* getDamageManager(ksys::act::Actor* actor) {
    return sead::DynamicCast<DamageManagerBase>(actor->getDamageMgr());
}

ksys::act::Actor* getPlayerActorOrNull() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return nullptr;
    return info->getPlayer_();
}

}  // namespace uking::act
