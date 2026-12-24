#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

class NoticedActorLinks;

// TODO: figure out what the flag is.
class ActorFlag40Filter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Food that has been placed by the player or dropped.
class PlacedFoodFilter : public ksys::act::AwarenessFilter {
public:
    explicit PlacedFoodFilter(ksys::act::Actor* actor) : mActor(actor) {}
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

private:
    /* 0x28 */ ksys::act::Actor* mActor;
};

/// Actors that a weapon can be ignited or electrified with.
class WeaponChemicalSourceFilter : public ksys::act::AwarenessFilter {
public:
    explicit WeaponChemicalSourceFilter(ksys::act::BaseProc* weapon) {
        mWeapon.acquire(weapon, false);
    }
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

    void setMinVoltage(f32 voltage) { mMinVoltage = voltage; }
    void enableFire() { mCanUseFire = true; }

private:
    /* 0x28 */ ksys::act::BaseProcLink mWeapon;
    /* 0x38 */ f32 mMinVoltage = sead::Mathf::maxNumber();
    /* 0x3c */ bool mCanUseFire = false;
};

class DoorFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Things that have been put down by the player, weapons and remote bombs.
class PutWeaponOrRemoteBombFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

class DroppedFoodFilter : public ksys::act::AwarenessFilter {
public:
    explicit DroppedFoodFilter(ksys::act::Actor* actor) : mActor(actor) {}
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

private:
    /* 0x28 */ ksys::act::Actor* mActor;
};

/// Enemies and actors with the AwarenessEnemySearchTarget tag.
class EnemySearchTargetFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Actors that are attacked by the race of an enemy.
class EnemyRaceTargetFilter : public ksys::act::AwarenessFilter {
public:
    explicit EnemyRaceTargetFilter(ksys::act::Actor* actor) : mActor(actor) {}
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

    sead::BitFlag8& getFlags() { return mFlags; }

protected:
    /* 0x28 */ ksys::act::Actor* mActor;
    /* 0x30 */ sead::BitFlag8 mFlags;
};

/// Same as EnemyRaceTargetFilter, but objects match as well.
class EnemyRaceTargetOrObjectFilter : public EnemyRaceTargetFilter {
public:
    using EnemyRaceTargetFilter::EnemyRaceTargetFilter;
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Same as EnemyRaceTargetFilter, but players that are attacking the actor with a special attack
/// are ignored.
class EnemyRaceTargetNotSpAttackingFilter : public EnemyRaceTargetFilter {
public:
    using EnemyRaceTargetFilter::EnemyRaceTargetFilter;
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Actors that are targeted by the player (or by Wolf Link) and that are attacked by the race of an
/// enemy.
// TODO: implement
class PlayerOrWolfLinkTargetFilter : public ksys::act::AwarenessFilter {
public:
    // 0x0000007100745bfc
    explicit PlayerOrWolfLinkTargetFilter(ksys::act::Actor* actor);
    // 0x0000007100746070
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

private:
    /* 0x28 */ ksys::act::Actor* mActor;
    /* 0x30 */ sead::BitFlag16 mFlags;
};

/// Noise sources that an enemy should pay attention to.
// TODO: implement
class EnemyNoiseTargetFilter : public EnemyRaceTargetFilter {
public:
    using EnemyRaceTargetFilter::EnemyRaceTargetFilter;
    // 0x00000071007456fc
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

    void setTarget(const ksys::act::BaseProcLink* target) { mTarget = target; }

private:
    /* 0x38 */ const ksys::act::BaseProcLink* mTarget = nullptr;
};

class ExplosivesFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

class EnemyFilter : public ksys::act::AwarenessFilter {
public:
    explicit EnemyFilter(NoticedActorLinks* links) : mNoticedActorLinks(links) {}
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

    void setLinks(NoticedActorLinks* links) { mNoticedActorLinks = links; }

private:
    /* 0x28 */ NoticedActorLinks* mNoticedActorLinks;
};

class HorseFilter : public ksys::act::AwarenessFilter {
public:
    HorseFilter();
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Actors that have a main rigid body or a character controller.
class PhysicsActorFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

class NightGlowFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

class NPCFilter : public ksys::act::AwarenessFilter {
public:
    NPCFilter() = default;
    NPCFilter(bool only_confront, bool ignore_flag_2000)
        : mOnlyConfront(only_confront), mIgnoreFlag2000(ignore_flag_2000) {}
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

    void setOnlyConfront(bool only_confront) { mOnlyConfront = only_confront; }

private:
    /* 0x28 */ bool mOnlyConfront = false;
    /* 0x29 */ bool mIgnoreFlag2000 = false;
};

class PlayerOrNPCFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// The player and anything that is ridden by the player.
class PlayerOrPlayerMountFilter : public ksys::act::AwarenessFilter {
public:
    PlayerOrPlayerMountFilter();
    ~PlayerOrPlayerMountFilter() override;
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

class PlayerFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Actors that can be broken by an enemy or an NPC that touches them.
class PressBreakByEnemyFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Parts of Stalfos that are close to an actor and to its home position.
class StalfosPartsFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
    void setUp(ksys::act::Actor* actor, f32 max_distance, f32 max_home_distance, f32 max_height);

private:
    /* 0x28 */ f32 mMaxDistanceSq;
    /* 0x2c */ f32 mMaxHomeDistanceSq;
    /* 0x30 */ f32 mMaxHeight;
    /* 0x34 */ sead::Vector3f mPos;
    /* 0x40 */ sead::Vector3f mHomePos;
};

class TagFilter : public ksys::act::AwarenessFilter {
public:
    explicit TagFilter(const sead::SafeString& tag) : mTag(tag) {}
    ~TagFilter() override;
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

private:
    /* 0x28 */ sead::SafeString mTag;
};

class SameActorFilter : public ksys::act::AwarenessFilter {
public:
    explicit SameActorFilter(const ksys::act::BaseProcLink& link) { mLink = link; }
    explicit SameActorFilter(const ksys::act::BaseProcLink* link) {
        if (link)
            mLink = *link;
        else
            mLink.reset();
    }
    void setLink(const ksys::act::BaseProcLink& link) { mLink = link; }
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

private:
    /* 0x28 */ ksys::act::BaseProcLink mLink;
};

/// An actor with a specific BaseProc ID.
class ActorIdFilter : public ksys::act::AwarenessFilter {
public:
    explicit ActorIdFilter(u32 id) : mId(id) {}
    // 0x00000071007472ec
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;

private:
    /* 0x28 */ u32 mId;
};

class CanPullOutGiantObjectFilter : public ksys::act::AwarenessFilter {
public:
    CanPullOutGiantObjectFilter();
    ~CanPullOutGiantObjectFilter() override;
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Weapons that are not held by anyone and that can be targeted.
class UnheldWeaponFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

/// Same as UnheldWeaponFilter, but weapons with the EnemyNotPick tag are ignored.
class EnemyPickableWeaponFilter : public UnheldWeaponFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

class AliveEnemyOrWolfOrBearFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

}  // namespace uking::act
