#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Damage/actDamageMgrPlayer.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actMotorcycle.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::act {

static bool isHoldEvent5Active(const ksys::act::Actor* actor) {
    return actor->getASList()->checkEvent(5, nullptr, 0, 0, &ksys::as::ASPlayer::checkHoldEvent,
                                          true);
}

void AcceptLSwordDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                      ksys::act::DamageCallbackDataBase* data) {
    if (*a4 != 1 || (*a5 != 5 && *a5 != 2) || !mDamageManager)
        return;
    auto* actor = mDamageManager->mActor;
    if (actor->getASList() && isHoldEvent5Active(actor))
        *a5 = 15;
}

void AcceptOnlyBombDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                        ksys::act::DamageCallbackDataBase* data) {
    const s32 reaction = *a5;
    if (reaction < 3 || (reaction >= 29 && mIsThroughDieAttribute) || !mDamageManager)
        return;

    if (mIsThroughEffectiveDamage && (mDamageManager->checkDamageFlags(1) || *a5 == 22)) {
        *a5 = 21;
        return;
    }
    if (*a4 != 4)
        *a5 = 2;
}

void AppearFromTargetDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                          ksys::act::DamageCallbackDataBase* data) {
    if (*a4 == 15) {
        *a4 = -1;
        *a5 = -1;
        *a1 = 0;
    }
}

void EnemyLiftedDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                     ksys::act::DamageCallbackDataBase* data) {
    const s32 reaction = *a5;
    if (reaction != -1 && reaction <= 21)
        *a5 = 2;
}

void ThroughArrowDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                      ksys::act::DamageCallbackDataBase* data) {
    if (*a4 == 3) {
        *a5 = -1;
        *a1 = 0;
    }
}

void BlowOffDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                 ksys::act::DamageCallbackDataBase* data) {
    auto* damage_mgr = sead::DynamicCast<DamageMgr>(mDamageManager);
    if (damage_mgr && damage_mgr->getDamageFlags().isOn(0x20) && *a5 == 3)
        *a5 = 22;
}

void GuardJustDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                   ksys::act::DamageCallbackDataBase* data) {
    if ((*a5 == 7 || *a5 == 8) && *a1 == 0)
        *a1 = mDamage;
}

void DefenselessDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                     ksys::act::DamageCallbackDataBase* data) {
    switch (*a5) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 15:
    case 17:
    case 21:
        *a5 = 22;
        break;
    default:
        break;
    }
}

void AllNoDamageDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                     ksys::act::DamageCallbackDataBase* data) {
    if (!_24)
        return;

    if (!_25) {
        const auto* damage_data = sead::DynamicCast<DamageCallbackData>(data);
        if (damage_data && damage_data->damage_flags.isOn(0x840000))
            return;
    }

    *a1 = 0;
    if (s32(*a5) >= 2)
        *a5 = 1;
    if (auto* damage_data = sead::DynamicCast<DamageCallbackData>(data))
        damage_data->damage_flags.makeAllZero();
}

void FixedNoActionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                       ksys::act::DamageCallbackDataBase* data) {
    if (*a5 != u32(-1))
        *a5 = 1;
}

void MiniGolemLiftedDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                         ksys::act::DamageCallbackDataBase* data) {
    const s32 reaction = *a5;
    if (reaction == -1)
        return;

    if (mActor) {
        const s32 damage = *a1;
        const s32* life = mActor->getLife();
        const bool is_dead = (life ? *life : 1) <= damage;
        if (reaction > 27 || is_dead)
            return;
    } else if (reaction > 27) {
        return;
    }
    *a5 = 1;
}

void IgnoreHorseDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                     ksys::act::DamageCallbackDataBase* data) {
    if (s32(*a1) < 1 || !mDamageManager->mActor)
        return;
    auto* info = getSensorAttackInfo(mDamageManager->mActor, 0);
    if (info && info->hasAttackAttr(0x1000000)) {
        *a1 = 0;
        *a2 = 0;
        *a3 = 0;
        *a4 = -1;
        *a5 = -1;
    }
}

void IgnoreDrownDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                     ksys::act::DamageCallbackDataBase* data) {
    if (*a5 == 32) {
        *a5 = -1;
        *a4 = -1;
    }
}

void IgnoreGustDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                    ksys::act::DamageCallbackDataBase* data) {
    if (*a5 == 20) {
        *a5 = -1;
        *a1 = 0;
        *a4 = -1;
    }
}

void IgnoreMotorcycleDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                          ksys::act::DamageCallbackDataBase* data) {
    auto* damage_mgr = sead::DynamicCast<DamageMgr>(mDamageManager);
    ksys::act::ActorLinkConstDataAccess accessor;
    if (damage_mgr && damage_mgr->getDamageType() == DamageMgr::Impulse &&
        ksys::act::acquireActor(damage_mgr->getAttacker(), &accessor) &&
        isMotorcycleFromAccess(accessor)) {
        *a1 = 0;
        *a5 = -1;
        *a4 = -1;
        *a2 = 0;
        *a3 = 0;
    }
}

void IgnoreMultiDamageDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                           ksys::act::DamageCallbackDataBase* data) {
    auto* damage_mgr = mDamageManager;
    if (!damage_mgr)
        return;
    if (mEnableFlags.isOn(EnableFlag::Critical) &&
        (damage_mgr->checkDamageFlags(0) || damage_mgr->checkDamageFlags(7) ||
         damage_mgr->checkDamageFlags(11))) {
        return;
    }

    switch (*a5) {
    case 15:
        if (mEnableFlags.isOn(EnableFlag::SmallHit))
            return;
        break;
    case 17:
        if (mEnableFlags.isOn(EnableFlag::MiddleHit))
            return;
        break;
    case 20:
        if (!mEnableFlags.isOn(EnableFlag::Gust))
            *a5 = 2;
        return;
    case 21:
        if (mEnableFlags.isOn(EnableFlag::LargeHit))
            return;
        break;
    case 22:
        if (mEnableFlags.isOn(EnableFlag::BlowOff))
            return;
        break;
    default:
        return;
    }

    if (!isHoldEvent5Active(damage_mgr->mActor) && !isSlowTimeMaybe())
        *a5 = 2;
}

void IgnoreReboundDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                       ksys::act::DamageCallbackDataBase* data) {
    if (!mDamageManager)
        return;

    switch (*a5) {
    case 6:
        if (mEnableFlags.isOn(EnableFlag::Rebound))
            return;
        break;
    case 7:
        if (mEnableFlags.isOn(EnableFlag::ReboundStrong))
            return;
        break;
    case 8:
        if (mEnableFlags.isOn(EnableFlag::ReboundSuper))
            return;
        break;
    default:
        return;
    }

    if (!isHoldEvent5Active(mDamageManager->mActor) && !isSlowTimeMaybe())
        *a5 = 2;
}

void IgnoreSmallHitDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                        ksys::act::DamageCallbackDataBase* data) {
    if (*a5 != 15 && *a5 != 5)
        return;
    auto* damage_mgr = mDamageManager;
    if (!damage_mgr)
        return;

    auto* actor = damage_mgr->mActor;
    if (isHoldEvent5Active(actor) || isSlowTimeMaybe())
        return;

    if (!_24) {
        if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_40))
            return;
        auto* actor_damage_mgr = sead::DynamicCast<DamageMgr>(damage_mgr);
        if (actor_damage_mgr && actor_damage_mgr->getStasisDamageRecordCount() > 0)
            return;
    }
    *a5 = 2;
}

void PlayerDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                ksys::act::DamageCallbackDataBase* data) {
    if (*a5 != 12)
        return;
    auto* damage_mgr = sead::DynamicCast<DamageMgrPlayer>(mDamageManager);
    if (!damage_mgr)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(damage_mgr->getAttacker(), &accessor) &&
        accessor.getName() == "BeamosBeam") {
        damage_mgr->set232(true);
    }
}

void NoReactionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                    ksys::act::DamageCallbackDataBase* data) {
    if (s32(*a5) >= 3)
        *a5 = 2;
}

void NoWeakHitReactionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                           ksys::act::DamageCallbackDataBase* data) {
    auto* damage_mgr = sead::DynamicCast<DamageManagerBase>(mDamageManager);
    if (damage_mgr && damage_mgr->checkDamageFlags(0))
        return;
    if (s32(*a5) >= 3)
        *a5 = 2;
}

void PillarCrackDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                     ksys::act::DamageCallbackDataBase* data) {
    if (*a1 != 0 || s32(*a4) != _30 || !mActor)
        return;
    auto* info = getSensorAttackInfo(mActor, 0);
    if (info && info->attr.isOnAll(_34)) {
        const s32* life = mActor->getLife();
        *a1 = life ? *life : 1;
    }
}

void PopPoolDamageAttrDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                           ksys::act::DamageCallbackDataBase* data) {
    auto* damage_mgr = sead::DynamicCast<DamageMgr>(mDamageManager);
    if (!damage_mgr || damage_mgr->getDamageType() != DamageMgr::Stasis)
        return;

    if (*a5 == 5) {
        if (mAttrForSmall != -1)
            *a5 = mAttrForSmall;
    } else if (mAttrForFinish != -1) {
        *a5 = mAttrForFinish;
    }
}

void UnderSelectedReactionNoActionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                       ksys::act::DamageCallbackDataBase* data) {
    if (s32(*a5) != -1 && s32(*a5) < mReactionId)
        *a5 = 2;
}

}  // namespace uking::act
