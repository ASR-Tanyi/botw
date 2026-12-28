#include "Game/Actor/actAwarenessFilters.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNPC.h"
#include "Game/Actor/actRideable.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyRace.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

using ksys::act::AwarenessSource;

bool ActorFlag40Filter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(source->getActorLink(), &accessor);
    return accessor.sub_7100D10FB8();
}

bool PlacedFoodFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    auto* link = source->getActorLink();
    ksys::act::acquireActor(link, &accessor);
    if (!isEatTarget(mActor, link, -1))
        return false;
    return getLinkActorAIBool(link, "IsPlayerPut") || getLinkActorBoolParam(link, "IsDrop") ||
           ksys::act::isWeaponProfile(link) || accessor.checkFlagBit(0x1a);
}

bool WeaponChemicalSourceFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    auto* link = source->getActorLink();
    ksys::act::acquireActor(link, &accessor);
    if (mCanUseFire && accessor.sub_7100D13654(-1)) {
        ksys::act::ActorLinkConstDataAccess enemy_accessor;
        ksys::act::acquireActor(link, &enemy_accessor);
        return !Enemy::canEnemyStartBurnMaybe(enemy_accessor);
    }

    auto* weapon = sead::DynamicCast<ksys::act::Actor>(mWeapon.getProc(nullptr, nullptr));
    if (weapon && accessor.getChemicalVoltage() > mMinVoltage)
        return accessor.sub_7100D12FCC(weapon->getChemicalStuff());
    return false;
}

bool DoorFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;
    return ksys::act::isDoor(source->getActorLink());
}

bool PutWeaponOrRemoteBombFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    auto* link = source->getActorLink();
    ksys::act::acquireActor(link, &accessor);
    return getLinkActorAIBool(link, "IsPlayerPut") || ksys::act::isWeaponProfile(link) ||
           accessor.getName().findIndex("RemoteBomb") != -1;
}

bool DroppedFoodFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    return isEatTarget(mActor, source->getActorLink(), -1) &&
           getLinkActorBoolParam(source->getActorLink(), "IsDrop");
}

bool EnemySearchTargetFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    auto* link = source->getActorLink();
    if (ksys::act::isEnemyProfile(link))
        return true;
    return ksys::act::hasTag(link, ksys::act::tags::AwarenessEnemySearchTarget);
}

bool EnemyRaceTargetOrObjectFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    if (ksys::act::isNotLivingCreature(source->getActorLink()))
        return true;
    return EnemyRaceTargetFilter::isMatch(source);
}

bool EnemyRaceTargetFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    const auto* race = mActor->getParam()->getRes().mGParamList->getEnemyRace();
    if (race->mTargetActorType.ref().isEmpty())
        return false;

    auto* link = source->getActorLink();
    if (ai::isLinkedNpcFlagBit2000Set(link) ||
        ksys::act::hasTag(link, ksys::act::tags::EnemyNotTarget)) {
        return false;
    }

    if (ksys::act::isPlayerProfile(link)) {
        if (mFlags.isOnBit(0))
            return false;
        if (mFlags.isOnBit(2) && isActorInEnemyTeamOfLink(mActor, link))
            return false;
    } else if (mFlags.isOnBit(1)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        if (accessor.getProfile() != "WolfLink")
            return false;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (isEnemyRaceTargetByTag(mActor, accessor))
        return true;
    return isInEnemyRaceTargetActorType(mActor, accessor.getProfile());
}

bool EnemyRaceTargetNotSpAttackingFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(source->getActorLink(), &accessor);
    if (PlayerBase::getSpAttackTarget(accessor).hasProcById(mActor))
        return false;
    return EnemyRaceTargetFilter::isMatch(source);
}

bool ExplosivesFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;
    return ksys::act::hasTag(source->getActorLink(), ksys::act::tags::ExplosivesEnemyAI);
}

bool EnemyFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    auto* link = source->getActorLink();
    if (!ksys::act::isEnemyProfile(link))
        return false;
    if (mNoticedActorLinks && mNoticedActorLinks->hasLinkWithFlags(*link, 0x20, false))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return accessor.checkFlagBit(0x19) && !accessor.sub_7100D10FB8();
}

HorseFilter::HorseFilter() = default;

bool HorseFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(source->getActorLink(), &accessor);
    return accessor.getProfile() == "Horse";
}

bool PhysicsActorFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(source->getActorLink(), &accessor);
    return accessor.hasMainBodyOrController();
}

bool NightGlowFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;
    return ai::isNightGlowActive(source->getActorLink());
}

bool NPCFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(source->getActorLink(), &accessor);
    if (!accessor.isDerivedFrom<NPC>())
        return false;
    if (mOnlyConfront && !NPC::isConfrontAIMaybe(accessor))
        return false;
    if (mIgnoreFlag2000 && NPC::isFlagBit2000Set(accessor))
        return false;
    return true;
}

bool PlayerOrNPCFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    auto* link = source->getActorLink();
    if (ksys::act::isPlayerProfile(link))
        return true;
    return ksys::act::isNPCProfile(link);
}

PlayerOrPlayerMountFilter::PlayerOrPlayerMountFilter() = default;

PlayerOrPlayerMountFilter::~PlayerOrPlayerMountFilter() = default;

bool PlayerOrPlayerMountFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    auto* link = source->getActorLink();
    if (!link->hasProc())
        return false;
    if (ksys::act::isPlayerProfile(link))
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    auto* rideable = accessor.getRideable();
    if (rideable && rideable->getRiderType() == Rideable::RiderType::Player)
        return true;
    return false;
}

bool PlayerFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;
    return ksys::act::isPlayerProfile(source->getActorLink());
}

bool PressBreakByEnemyFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;
    return ksys::act::hasTag(source->getActorLink(), ksys::act::tags::IsPressBreakByEnNPC);
}

// NON_MATCHING: some branches that return false are merged in the original
bool StalfosPartsFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    auto* link = source->getActorLink();
    if (!ksys::act::isStalfosParts(link))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(link, &accessor)) {
        const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
        return sead::Mathf::abs(mPos.y - pos.y) <= mMaxHeight &&
               ksys::util::sqXZDistance(mPos, pos) <= mMaxDistanceSq &&
               ksys::util::sqXZDistance(mHomePos, pos) <= mMaxHomeDistanceSq;
    }
    return false;
}

void StalfosPartsFilter::setUp(ksys::act::Actor* actor, f32 max_distance, f32 max_home_distance,
                               f32 max_height) {
    actor->getHomePos(&mHomePos);
    actor->getMtx().getTranslation(mPos);
    mMaxHomeDistanceSq = max_home_distance * max_home_distance;
    mMaxDistanceSq = max_distance * max_distance;
    mMaxHeight = max_height;
}

// NON_MATCHING: the destructor of the string is not inlined away without a change to sead
TagFilter::~TagFilter() = default;

bool TagFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(source->getActorLink(), &accessor);
    return accessor.hasTag(mTag.cstr());
}

bool ActorIdFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;
    ksys::act::ActorLinkConstDataAccess accessor;
    return source->mActorLink.getId() == mId;
}

bool SameActorFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;
    return *source->getActorLink() == mLink;
}

CanPullOutGiantObjectFilter::CanPullOutGiantObjectFilter() = default;

CanPullOutGiantObjectFilter::~CanPullOutGiantObjectFilter() = default;

bool CanPullOutGiantObjectFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    auto* link = source->getActorLink();
    if (!link->hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return accessor.hasTag(ksys::act::tags::CanPullOutGiantObject);
}

bool UnheldWeaponFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    auto* link = source->getActorLink();
    if (!ksys::act::isWeaponProfile(link))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (Weapon::hasParentActor(accessor))
        return false;
    if (accessor.hasTag(ksys::act::tags::CanPullOutGiantObject))
        return false;
    return !Weapon::checkForbidAttentionSignal(accessor);
}

bool EnemyPickableWeaponFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;
    if (ksys::act::hasTag(source->getActorLink(), ksys::act::tags::EnemyNotPick))
        return false;
    return UnheldWeaponFilter::isMatch(source);
}

bool AliveEnemyOrWolfOrBearFilter::isMatch(ksys::act::AwarenessSourceBase* source_) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return false;

    auto* link = source->getActorLink();
    if (!link->hasProc() || !ksys::act::isAlive(link))
        return false;
    if (ksys::act::isEnemyProfile(link))
        return true;
    return ksys::act::isWolfOrBear(link);
}

}  // namespace uking::act
