#include "Game/Actor/Damage/actDamageMgr.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelUnit.h>
#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actMotorcycle.h"
#include "Game/Actor/actRagdollHelper.h"
#include "Game/Actor/actRideInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "Game/StasisMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actImpulseBaseProcLink.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

using ksys::act::DamageCause;

static const char* const sDamageSizeNames[] = {"Small", "Middle", "Large", "Huge"};

static ksys::act::BaseProcLink* getImpulseLink(ksys::act::Actor* actor) {
    auto* link = actor->getImpulseBaseProcLink();
    return link ? link : &ksys::act::getDummyBaseProcLink();
}

static s8 getCommonImpulseDamageLevel(s32 damage) {
    return sead::Mathi::clamp((damage - 1) / 4, 0, 2);
}

Struct20_2::Struct20_2() = default;

void Struct20_2::reset() {
    mField_1C = 0;
    mField_30 = false;

    Struct20::reset();
}

void Struct20_2::combineMaybe(ksys::act::Struct20Base* other) {
    Struct20_2* otherStruct = sead::DynamicCast<Struct20_2>(other);
    if (!otherStruct) {
        Struct20::combineMaybe(other);
        return;
    }

    mField_1C |= otherStruct->mField_1C;
    Struct20::combineMaybe(other);
    if (mField_18 == otherStruct->mField_18 && otherStruct->mField_30) {
        mField_30 = true;
        mField_20 = otherStruct->mField_20;
        mField_2C = otherStruct->mField_2C;
    }
}

bool DamageMgr::allocStruct20(sead::Heap* heap) {
    mStruct20_a = new (heap) Struct20_2;
    if (!mStruct20_a)
        return false;

    mStruct20_b = new (heap) Struct20_2;
    return mStruct20_b != nullptr;
}

void DamageMgr::preDelete1() {
    if (mStruct20_a) {
        delete mStruct20_a;
        mStruct20_a = nullptr;
    }
    if (mStruct20_b) {
        delete mStruct20_b;
        mStruct20_b = nullptr;
    }
}

DamageMgr::DamageMgr(ksys::act::Actor* actor)
    : DamageManagerBase(actor), mFallHighestPosY(actor->getMtx()(1, 3)),
      mAttackJustGuardedSender(actor), mAttackGuardedSender(actor), mAttackHadNoEffectSender(actor),
      mWeaponHitNoDamageSender(actor) {
    _216.set(9);
}

DamageMgr::~DamageMgr() = default;

// NON_MATCHING: the store that sets or clears flag 0x10 is not merged with the next one in the
// original
void DamageMgr::resetDamage() {
    DamageManagerBase::resetDamage();
    resetDamageState();

    mDefenceAddLevel = 0;
    mAttackInfoIdx = -1;
    mShieldGuardPower = 0;
    mFallHighestPosY = mActor->getMtx()(1, 3);
    mAttackJustGuardedReceiver.reset();
    mAttackGuardedReceiver.reset();
    mAttackHadNoEffectReceiver.reset();
    mDisabledDamageTypes.makeAllZero();
    mNoDamageTypes.makeAllZero();

    if (!actorHasContactCollector(mActor) || isBgGroundHit(mActor, false))
        _216.set(0x10);
    else
        _216.reset(0x10);
    _216.reset(0x1a0);
    _218.makeAllZero();
    updateMaxImpulseFromDamageParam();
    mStatusAttackInfoIdx = -1;
    mCause = {};
    mMotorcycleHitTimerMaybe = 0.0f;
}

void DamageMgr::resetDamageState() {
    resetDamageInfo();
    mAttackInfoIdx = -1;
    mAttackPowerMaybe = 0;
    mDamageFlags.makeAllZero();
    _218.makeAllZero();
    mWindDirectionMaybe.set(0, 0, 0);
    _216.reset(0x1a2);
    mStatusAttackInfoIdx = -1;
    mHasStasisDamage = false;
    mDamageType = -1;
}

static f32 getMaxImpulseThreshold(const ksys::res::DamageParam* param) {
    const f32 thresholds[] = {
        param->mImpulseThresholdLv0.ref(), param->mImpulseThresholdLv1.ref(),
        param->mImpulseThresholdLv2.ref(), param->mImpulseThresholdLv3.ref(),
        param->mImpulseThresholdLv4.ref(),
    };
    for (f32 threshold : thresholds) {
        if (threshold >= 0.0f)
            return threshold;
    }
    return -1.0f;
}

void DamageMgr::updateMaxImpulseFromDamageParam() {
    auto* param = getActorDamageParam();
    if (!param || param->mIsCommonCalcImpuleDamage.ref())
        return;

    if (auto* controller = mActor->getCharacterController())
        controller->setMaxImpulse(getMaxImpulseThreshold(param) * mImpulseThresholdScale);
    else if (auto* body = mActor->getMainBody())
        body->setMaxImpulse(getMaxImpulseThreshold(param) * mImpulseThresholdScale);
}

bool hasAtkOrDamageParamMaybe(ksys::act::Actor* actor) {
    if (actor->getAtk())
        return true;
    auto* param = actor->getParam();
    return param->getRes().mDamageParam &&
           !param->isDummyParam(ksys::res::ActorLink::User::DamageParam);
}

DamageManagerBase* makeDamageMgr(ksys::act::Actor* actor, sead::Heap* heap) {
    auto* mgr = new (heap) DamageMgr(actor);
    if (!mgr)
        return nullptr;

    const s32 num_callbacks = mgr->getNumCallbacks();
    if (num_callbacks != 0) {
        mgr->mCallbacks.tryAllocBuffer(num_callbacks, heap);
        mgr->mCallbacks.fill(nullptr);
    }

    if ((num_callbacks == 0 || mgr->mCallbacks.isBufferReady()) && mgr->allocStruct20(heap) &&
        mgr->initCallbacks(heap)) {
        return mgr;
    }

    mgr->freeCallbacks();
    mgr->preDelete1();
    mgr->preDelete2();
    delete mgr;
    return nullptr;
}

// NON_MATCHING: different order of the stores of the inlined resetDamageState
void DamageMgr::calcDamage() {
    if (mStasisDamageRecords && mActor && mActor->getModel())
        mStasisDamageRecords->updateFlashColor(mActor->getModel(), false);

    resetDamageState();

    if (mMotorcycleHitTimerMaybe > 0.0f)
        ksys::Timer::update(&mMotorcycleHitTimerMaybe, -1.0f);

    if (mStasisDamageRecords && !mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_40)) {
        auto* actor = sead::DynamicCast<DynamicActor>(mActor);
        if (actor && actor->hasElementState(DamageStatus::Ice) && actor->isIceBreakableByAtk())
            actor->clearElementState(DamageStatus::Ice);

        if (mStasisDamageRecords->pop(this)) {
            StasisMgr::instance()->sub_71006815F4(&mStasisDamageRecords);
            mDamageType = Stasis;
        }
        updateFallDamageState();
    }

    u32 request_damage = 0;
    u32 request_f48 = 0;
    u32 request_f50 = -1;
    u32 request_f54 = -1;
    u32 request_min_damage = 0;
    handleDamageForPlayer(&request_damage, &request_f48, &request_min_damage, &request_f50,
                          &request_f54);

    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Alive) || mField_34)
        return;

    _216.reset(0x80);

    if (!mDisabledDamageTypes.isOnBit(Environment)) {
        s32 damage = 0, f48 = 0, min_damage = 0, f50 = -1, f54 = -1, f40 = 0;
        if (calcSpecialDamage(&damage, &f48, &min_damage, &f50, &f54, &f40)) {
            if (mNoDamageTypes.isOnBit(Environment))
                damage = 0;
            applyDamageOfType(Environment, 6, true, damage, f48, min_damage, f50, f54, f40);
        }
    }

    SensorAttackInfo* attack_info = nullptr;
    s32 attack_damage = 0;
    if (!mDisabledDamageTypes.isOnBit(Attack)) {
        const s32 num = getNumSensorAttackInfo(mActor);
        s32 info_idx = -1;
        for (s32 i = 0; i < num; ++i) {
            auto* info = getSensorAttackInfo(mActor, i);
            if (!info->hasAttackType(0x800) && !shouldIgnoreAttackFrom(&info->_d8) &&
                !shouldIgnoreAttackFrom(&info->_e8)) {
                info_idx = i;
                break;
            }
        }
        mAttackInfoIdx = info_idx;

        s32 damage = 0, f48 = 0, min_damage = 0, f50 = -1, f54 = -1, f40 = 0;
        s32 reaction = -1;
        if (calcAttackDamage(&damage, &f48, &min_damage, &f50, &f54, &f40)) {
            if (mAttackInfoIdx >= 0)
                attack_info = getSensorAttackInfo(mActor, mAttackInfoIdx);
            if (attack_info) {
                auto* chemical = mActor->getChemicalStuff();
                if (chemical && chemical->isIgnitable() && attack_info->hasAttackAttr(0x200))
                    _216.set(0x80);
                mAttackPowerMaybe = attack_info->power;
            }
            if (auto* chemical = mActor->getChemicalStuff(); chemical && chemical->isIgnitable()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(getDamageSourceProcLink(), &accessor);
                if (accessor.isChemicalObjectBurningMaybe(-1))
                    _216.set(0x80);
            }
            reaction = f54;
            if (isGuardDamageType11To13Maybe(reaction))
                _218.set(2);
            else
                _218.set(1);
        } else {
            damage = 0;
            f48 = 0;
            min_damage = 0;
            f50 = -1;
            f54 = -1;
            f40 = 0;
        }

        if (mNoDamageTypes.isOnBit(Attack))
            damage = 0;
        applyDamageOfType(Attack, 0, true, damage, f48, min_damage, f50, reaction, f40);
        attack_damage = damage;
    }

    if (!mDisabledDamageTypes.isOnBit(Impulse)) {
        s32 damage = 0, f48 = 0, min_damage = 0, f50 = -1, f54 = -1, f40 = 0;
        s32 reaction = -1;
        if (calcImpulseDamage(&damage, &f48, &min_damage, &f50, &f54, &f40)) {
            if (auto* chemical = mActor->getChemicalStuff(); chemical && chemical->isIgnitable()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(getDamageSourceProcLink(), &accessor);
                if (accessor.isChemicalObjectBurningMaybe(-1))
                    _216.set(0x80);
            }
            mAttackPowerMaybe += getImpulse2Damage();
            reaction = f54;
            if (isGuardDamageType11To13Maybe(reaction))
                _218.set(8);
            else
                _218.set(4);
        } else {
            damage = 0;
            f48 = 0;
            min_damage = 0;
            f50 = -1;
            f54 = -1;
            f40 = 0;
        }

        if (mNoDamageTypes.isOnBit(Impulse))
            damage = 0;
        applyDamageOfType(Impulse, 2, true, damage, f48, min_damage, f50, reaction, f40);
    }

    if (!mDisabledDamageTypes.isOnBit(Fall)) {
        s32 damage = 0, f48 = 0, min_damage = 0, f50 = -1, f54 = -1, f40 = 0;
        if (!calcFallDamage(&damage, &f48, &min_damage, &f50, &f54, &f40)) {
            damage = 0;
            f48 = 0;
            min_damage = 0;
            f50 = -1;
            f54 = -1;
            f40 = 0;
        }
        if (mNoDamageTypes.isOnBit(Fall))
            damage = 0;
        applyDamageOfType(Fall, 3, false, damage, f48, min_damage, f50, f54, f40);
    }

    if (addDamage(Requested, request_damage, request_f48, request_min_damage, request_f50,
                  request_f54, 0)) {
        mDamageType = Requested;
    }

    if (attack_info) {
        const s32* life = mActor->getLife();
        if ((life ? *life : 1) > attack_damage ||
            mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_40)) {
            const sead::SafeString body_name = attack_info->body->getHkBodyName();
            if (body_name != "TgtRope")
                applyAttackImpulseFromAttackInfo0(mActor);
        }
    }

    {
        DamageCallbackData data;
        data.damage_flags = mDamageFlags;
        callDamageCallbacks(4, reinterpret_cast<u32*>(&mDamage), &mField_48,
                            reinterpret_cast<u32*>(&mMinDmg), reinterpret_cast<u32*>(&mField_50),
                            reinterpret_cast<u32*>(&mField_54), reinterpret_cast<u64>(&data));
        mDamageFlags = data.damage_flags;
    }
    mDamage = s32(f32(mDamage));

    if (mField_54 != 0x22 && _216.isOn(2) &&
        mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_40)) {
        if (!mStasisDamageRecords) {
            mStasisDamageRecords = StasisMgr::instance()->getStasisDamageRecordByActor(mActor);
        }
        if (mStasisDamageRecords)
            mStasisDamageRecords->push(this, mActor);

        const s32 type = mDamageType;
        const s32 info_idx = mAttackInfoIdx;
        resetDamageState();
        mAttackInfoIdx = info_idx;
        mHasStasisDamage = true;
        if (type == Attack)
            mDamageType = AttackInStasis;
        else if (type == Impulse)
            mDamageType = ImpulseInStasis;
    }

    updateFallDamageState();
}

inline bool DamageMgr::hasRagdollContact(DynamicActor* actor) const {
    auto* ragdoll = actor->getRagdollHelper();
    if (!ragdoll || !ragdoll->isFullyActive())
        return false;
    auto* physics = mActor->getPhysics();
    return physics && physics->hasRagdollContactPointInfo();
}

void DamageMgr::updateFallDamageState() {
    auto* actor = sead::DynamicCast<DynamicActor>(mActor);
    if (!actor)
        return;

    mFallHighestPosY = actor->getFallHighestPosY();
    if (!actorHasContactCollector(actor))
        return;

    const bool ragdoll_contact = hasRagdollContact(actor);
    const bool ground_hit = isBgGroundHit(actor, false);
    if (ragdoll_contact || ground_hit)
        _216.set(0x10);
    else
        _216.reset(0x10);
}

bool DamageMgr::calcSpecialDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                  s32* f40) {
    auto* actor = mActor;
    const auto* param = getActorDamageParam();
    if (!param)
        return false;

    if (mResistThunder < 1.0f && param->mLightningAffect.ref() && actor->isStruckByLightning()) {
        *damage = param->mLightningDamage.ref() * (1.0f - mResistThunder);
        *f48 = 0;
        *f50 = 11;
        *f54 = 22;
        *f40 = 4;
        *min_damage = 0;
        _216.set(0x20);
        return true;
    }

    if (calcDrowningDamage(damage, f48, min_damage, f50, f54, f40))
        return true;

    if (param->mGustAffect.ref()) {
        auto* chemical = mActor->getChemicalStuff();
        if (chemical && chemical->checkFlagsBC(0x2000)) {
            mWindDirectionMaybe = chemical->get12c();
            *damage = 0;
            *f48 = 0;
            *f50 = 12;
            *f54 = 20;
            *f40 = 2;
            *min_damage = 0;
            return true;
        }
    }

    return false;
}

inline void DamageMgr::callDamageCallbacksForType(s32 event, s32 type, u32* damage, s32* f48,
                                                  u32* min_damage, u32* f50, u32* f54) {
    const s32 prev_type = mDamageType;
    mDamageType = type;
    DamageCallbackData data;
    data.damage_flags = mDamageFlags;
    callDamageCallbacks(event, damage, f48, min_damage, f50, f54, reinterpret_cast<u64>(&data));
    mDamageFlags = data.damage_flags;
    mDamageType = prev_type;
}

bool DamageMgr::applyDamageOfType(s32 type, s32 callback_event, bool a3, u32 damage, s32 f48,
                                  u32 min_damage, u32 f50, u32 f54, s32 f40) {
    callDamageCallbacksForType(callback_event, type, &damage, &f48, &min_damage, &f50, &f54);

    if (type == Attack && hasSensorAttackInfo(mActor)) {
        const s32 level = getDamageFromTypeIndex(f50);
        if (checkDamageFlag8AtLevel(level)) {
            const auto has_no_effect = [&] {
                if (checkDamageFlag32AtLevel(level) || ksys::act::isPlayerProfile(mActor)) {
                    if (f54 < 9 || f54 > 14)
                        return false;
                    return s32(damage) < 1;
                }
                return !(s32(damage) > 0);
            };
            if (has_no_effect() && mAttackInfoIdx >= 0) {
                auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
                if (info && info->_e8.hasProcInCalcState())
                    mWeaponHitNoDamageSender.sendMessageToProcLink(&info->_e8, true);
            }
        }
    }

    if (!addDamage(type, damage, f48, min_damage, f50, f54, f40))
        return false;

    mDamageType = type;
    setFlag216(2, a3);
    auto* ride_info = mActor->getRideInfo();
    if (ride_info && ride_info->isRidingMaybe())
        mDamageFlags.set(0x20000);
    return true;
}

// NON_MATCHING: the result of the weak point check is tested differently
bool DamageMgr::calcAttackDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                 s32* f40) {
    auto* actor = mActor;
    if (!hasSensorAttackInfo(actor))
        return false;
    if (mAttackInfoIdx < 0)
        return false;
    auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
    if (!info)
        return false;

    if (shouldIgnoreAttackFrom(&info->_d8))
        return false;
    if (shouldIgnoreAttackFrom(&info->_e8))
        return false;
    if (info->hasAttackType(0x800))
        return false;
    if (info->hasAttackType(0x800))
        return false;
    if (info->hasAttackType(0x20))
        return false;
    if (info->hasAttackType(0x100))
        return false;
    if (info->hasAttackType(0x80))
        return false;

    if (info->dir_type != -1 && _210.isOnBit(info->dir_type)) {
        mAttackHadNoEffectSender.setSender(mActor);
        mAttackHadNoEffectSender.sendMessageToProcLink(&info->_d8, true);
        return false;
    }

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->_d8, &accessor);
        if (accessor.getName() == "Enemy_Bee_Swarm")
            mDamageFlags.set(0x200000);
    }

    if (info->hasAttackAttr(0x400000))
        *f40 = 5;
    else if (info->hasAttackAttr(1))
        *f40 = 1;
    else if (info->hasAttackAttr(2))
        *f40 = 2;
    else if (info->hasAttackAttr(4))
        *f40 = 3;
    else
        *f40 = 0;

    if (info->hasAttackAttr(0x40))
        mDamageFlags.set(4);
    if (info->hasAttackAttr(0x2000))
        mDamageFlags.set(8);
    if (info->hasAttackAttr(0x4000))
        mDamageFlags.set(0x10);
    if (info->hasAttackAttr(0x10000))
        mDamageFlags.set(0x200);
    if (info->hasAttackAttr(0x200000))
        mDamageFlags.set(0x8000);

    if (info->hasAttackAttr(0x8000000)) {
        const auto* param = getActorDamageParam();
        if (param && param->mVanishAffect.ref()) {
            *f50 = getDamageReactionTypeFromAttack(info);
            *f54 = 34;
            *f48 = 9999;
            *min_damage = 0;
            return true;
        }
    }

    if (isReactionOnlyAttack(info)) {
        calcReactionOnlyAttack(info, damage, f48, min_damage, f50, f54);
    } else {
        *min_damage = 0;
        if (info->hasAttackType(0x400)) {
            *f50 = getDamageReactionTypeFromAttack(info);
            *f54 = 19;
            *f48 = info->_ac;
            *damage = reduceAttackDamage(info, info->power);
        } else if (info->hasAttackType(0x4000)) {
            *f50 = 18;
            *f54 = 27;
            *f48 = 9999;
            *damage = info->power;
        } else {
            calcNormalAttackDamage(actor, info, damage, f48, f50, f54);
        }
    }

    *damage = s32(f32(*damage));
    applyIceBreakDamageRatio(Attack, damage, f48, min_damage, f50, f54);
    return *f54 != -1;
}

KSYS_ALWAYS_INLINE inline void DamageMgr::calcReactionOnlyAttack(SensorAttackInfo* info,
                                                                 s32* damage, s32* f48,
                                                                 s32* min_damage, s32* f50,
                                                                 s32* f54) {
    if (info->hasAttackType(0x1000) && info->flags & 8)
        mDamageFlags.set(0x40);

    *f50 = getDamageReactionTypeFromAttack(info);
    *damage = 0;
    *f48 = 0;

    if (info->flags & 2) {
        *f54 = 13;
        *min_damage = 0;
        if (info->power <= mShieldGuardPower)
            mAttackGuardedSender.sendMessageToProcLink(&info->_d8, true);
    } else if (info->hasAttackAttr(0x8000)) {
        *f54 = 10;
        *min_damage = info->_b4;
    } else if (info->hasAttackAttr(0x100)) {
        *f54 = 9;
        *min_damage = info->_b4;
    } else if (!ksys::act::isPlayerProfile(mActor) &&
               (info->hasAttackType(2) || info->hasAttackAttr(2) || info->hasAttackAttr(4))) {
        *f54 = info->hasAttackType(8) ? 12 : 11;
        *min_damage = info->_b4;
    } else {
        *f54 = 12;
        *min_damage = info->_b4;
        if (info->power <= mShieldGuardPower)
            mAttackGuardedSender.sendMessageToProcLink(&info->_d8, true);
    }
}

inline s32 DamageMgr::reduceAttackDamage(SensorAttackInfo* info, s32 damage) {
    const s32 defence = mDefenceAddLevel;
    const bool is_ancient = ksys::act::hasTag(&info->_d8, ksys::act::tags::AncientGuardTarget) ||
                            ksys::act::hasTag(&info->_e8, ksys::act::tags::AncientGuardTarget);
    const f32 ratio = is_ancient ? mReduceAncientEnemyDamage : 1.0f;
    if (damage < 1)
        return 0;
    return sead::Mathi::clampMin(s32((damage - defence) * ratio), info->_b8);
}

KSYS_ALWAYS_INLINE inline void DamageMgr::calcNormalAttackDamage(ksys::act::Actor* actor,
                                                                 SensorAttackInfo* info,
                                                                 s32* damage, s32* f48, s32* f50,
                                                                 s32* f54) {
    const auto* param = getActorDamageParam();
    const auto get_life = [actor] {
        const s32* life = actor->getLife();
        return life ? *life : 1;
    };

    if (param && param->mHammerAffect.ref() && info->hasAttackAttr(0x1000)) {
        *f50 = getDamageReactionTypeFromAttack(info);
        *f54 = 30;
        *f48 = info->_ac;
        *damage = get_life();
    } else if (info->flags & 4) {
        *f50 = getDamageReactionTypeFromAttack(info);
        *f54 = *f54 == 30 ? *f54 : 22;
        *f48 = info->_ac;
        *damage = get_life();
    } else if (isSilentKillAttack(actor, info)) {
        *f50 = getDamageReactionTypeFromAttack(info);
        *f54 = *f54 == 30 ? *f54 : 22;
        *f48 = info->_ac;
        auto* global = ksys::act::GlobalParameter::instance();
        const auto* global_param = global ? global->getGlobalParam() : nullptr;
        *damage = info->power;
        if (global_param) {
            *damage = *damage * global_param->mSilentAttackRatio.ref();
            *damage = param->mSillentKillMultRatio.ref() * *damage;
            *damage += param->mSillentKillAddDamage.ref();
        }
        mDamageFlags.set(0x400);
    } else {
        *f50 = getDamageReactionTypeFromAttack(info);
        calcAttackDamageFromImpactMaybe(damage, f48, f54, actor, info);
        if (*f54 == 30) {
            *damage = get_life();
        } else if (info->power != 0) {
            *damage = reduceAttackDamage(info, *damage);
            if (info->hasAttackAttr(0x4000)) {
                if (!checkDamageFlag1AtLevel(1))
                    *damage = 0;
            } else if (info->hasAttackType(8)) {
                if (!checkDamageFlag1AtLevel(2))
                    *damage = 0;
            } else {
                if (!checkDamageFlag1AtLevel(0))
                    *damage = 0;
            }
        }
    }

    if (!isIceBreakableByAtk()) {
        if (!mDamageFlags.isOn(0x400)) {
            if (ksys::act::isEnemyProfile(mActor) || ksys::act::isPreyOrSwarm(mActor)) {
                if (info->hasAttackAttr(0x20000) && *damage >= 1) {
                    *damage = DamageInfoMgr::getCriticalAttackRatio() * *damage;
                    if (param->mIsCriticalBlowOff.ref())
                        *f54 = 22;
                    mDamageFlags.set(0x80);
                }
                if (checkDamageFlag16AtCurrentLevel() && info->hasAttackAttr(0x100000))
                    mDamageFlags.set(0x800);
            }

            if (param && info->hasAttackAttr(0x80))
                applyWeakPointDamage(info, param, damage, f54);
        }

        if (ksys::act::hasTag(mActor, ksys::act::tags::EffectiveAncientArrow)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&info->_e8, &accessor);
            if (Bullet::isDamageScaleEnabled(accessor))
                *damage = Bullet::getDamageScale(accessor) * *damage;
        }

        if (isAttackSpHitTarget(mActor, &info->_e8, mDamageFlags.isOn(1))) {
            *damage = getAttackSpHitDamageRatio(mActor, &info->_e8) * *damage;
            *damage += getAttackSpHitDamage(mActor);
            mDamageFlags.set(2);
        }

        if (!mDamageFlags.isOn(0xc83) && info->hasAttackAttr(0x2000000)) {
            f32 ratio = 1.5f;
            if (auto* global = ksys::act::GlobalParameter::instance()) {
                if (auto* global_param = global->getGlobalParam())
                    ratio = global_param->mBooerangAttackRatio.ref();
            }
            *damage = ratio * *damage;
            mDamageFlags.set(0x10000);
        }
    }

    if (isOneHitObliterator(&info->_e8, true)) {
        param = getActorDamageParam();
        if (*damage > 0 || (param && param->mHammerAffect.ref())) {
            *damage = mActor->getMaxLife();
            *f54 = 30;
            mDamageFlags.set(0x80);
            *f50 = getDamageReactionTypeFromAttack(info);
            *f48 = info->_ac;

            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&info->_e8, &accessor);
            mActor->sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x80000e0),
                                nullptr, true);
        }
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&info->_e8, &accessor) && isMotorcycleFromAccess(accessor))
        mDamageFlags.set(0x800000);
    if (info->hasAttackAttr(0x8000))
        mDamageFlags.set(0x20);
    if (info->hasAttackAttr(0x40000))
        mDamageFlags.set(0x100);
    if (info->hasAttackAttr(0x1000000))
        mDamageFlags.set(0x40000);
    if (info->hasAttackAttr(0x40000000))
        mDamageFlags.set(0x80000);
}

KSYS_ALWAYS_INLINE inline bool DamageMgr::checkWeakPointHit(SensorAttackInfo* info,
                                                            const ksys::res::DamageParam* param,
                                                            bool* no_ui) {
    for (u32 i = 0; i < 2; ++i) {
        f32 calc_area;
        f32 area;
        bool no_ui_flag;
        switch (i) {
        case 0:
            calc_area = param->mWeakPointCalcArea.ref();
            area = param->mWeakPointArea.ref();
            no_ui_flag = param->mWeakPointNoUIFlag.ref();
            break;
        case 1:
            calc_area = param->mWeakPointCalcArea2.ref();
            area = param->mWeakPointArea2.ref();
            no_ui_flag = param->mWeakPointNoUIFlag2.ref();
            break;
        default:
            continue;
        }
        if (!(calc_area > 0.0f))
            continue;

        sead::Vector3f offset, pos, calc_offset;
        if (!getWeakPointTransform(&pos, &calc_offset, &offset, param, i))
            continue;

        const sead::Vector3f hit_pos = info->pos;
        if ((hit_pos - (pos + calc_offset)).length() <= calc_area) {
            sead::Vector3f dir = info->velocity;
            dir.normalize();
            const sead::Vector3f diff = hit_pos - (pos + offset);
            if ((diff - dir * dir.dot(diff)).length() <= area) {
                *no_ui = no_ui_flag ||
                         info->attack_layer != ksys::phys::ContactLayer::SensorAttackPlayer;
                return true;
            }
        }
    }
    return false;
}

KSYS_ALWAYS_INLINE inline void DamageMgr::applyWeakPointDamage(SensorAttackInfo* info,
                                                               const ksys::res::DamageParam* param,
                                                               s32* damage, s32* f54) {
    bool no_ui = false;
    const bool is_hit = checkWeakPointHit(info, param, &no_ui);
    if (_216.isOn(8) && is_hit) {
        *damage = param->mWeakPointRatio.ref() * *damage;
        *f54 = 22;
        mDamageFlags.set(1);
        if (no_ui)
            mDamageFlags.set(0x2000);
    }
}

// NON_MATCHING: regalloc
bool DamageMgr::calcImpulseDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                  s32* f40) {
    if (!_216.isOn(1))
        return false;

    auto* actor = mActor;
    if (shouldIgnoreImpulseDamage(getImpulseLink(actor)))
        return false;

    const auto* param = getActorDamageParam();
    if (param && param->mIsHeavyBreak.ref()) {
        const auto* link = actor->getImpulseBaseProcLink();
        if (link && link->mFlags.isOn(8)) {
            *damage = actor->getMaxLife();
            *f54 = 30;
            mDamageFlags.set(0x20);
            return true;
        }
    }

    s32 impulse_damage = getImpulse2Damage();
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(getImpulseLink(mActor), &accessor);

    if (isMotorcycleFromAccess(accessor)) {
        if (mMotorcycleHitTimerMaybe > 0.0f) {
            impulse_damage = 0;
        } else {
            if (mMotorcycleHitTimerMaybe <= 0.0f)
                mMotorcycleHitTimerMaybe = 15.0f;

            sead::Vector3f velocity;
            if (impulse_damage > 0 && getMotorcycleLinearVelocityFromAccess(accessor, &velocity)) {
                if (velocity.length() < 7.5f) {
                    impulse_damage = 0;
                } else if (isMotorcycleHitByGiantOrGolemFromAccess(accessor)) {
                    impulse_damage = 0;
                } else if (ksys::act::hasTag(actor, ksys::act::tags::EnemyOctarock)) {
                    const auto pos = actor->getMtx().getTranslation();
                    const auto diff = accessor.getActorMtx().getTranslation() - pos;
                    if (diff.dot(velocity) > 0.0f)
                        impulse_damage = 0;
                }
            }
        }
    }

    const auto* link = actor->getImpulseBaseProcLink();
    if (link && link->mFlags.isOn(1)) {
        if (auto* combat_actor = sead::DynamicCast<CombatActor>(actor)) {
            sead::Vector3f dir;
            sead::Vector3f up = getActorGravity(combat_actor);
            up.normalize();

            link = combat_actor->getImpulseBaseProcLink();
            ksys::util::projectOnPlane(&dir,
                                       link == nullptr ? sead::Vector3f::ez : link->mDirection, up);
            dir.normalize();

            const sead::Vector3f front = combat_actor->getMtx().getBase(2);
            const sead::Vector3f attacker_dir = -dir;
            const f32 guardable_angle = combat_actor->getGuardableAngle();
            if (front.dot(attacker_dir) >= std::cos(guardable_angle)) {
                bool guarded = false;
                if (combat_actor->isGuardJust()) {
                    *f50 = 6;
                    *f54 = 13;
                    *damage = 0;
                    *min_damage = 0;
                    mAttackJustGuardedSender.sendMessageToProcLink(getImpulseLink(actor), true);
                    guarded = true;
                } else if (combat_actor->isGuard()) {
                    *f50 = 6;
                    *f54 = 12;
                    *damage = 0;
                    *min_damage = 1;
                    guarded = true;
                }
                if (guarded) {
                    if (impulse_damage <= mShieldGuardPower)
                        mAttackGuardedSender.sendMessageToProcLink(getImpulseLink(actor), true);
                    return true;
                }
            }
        }
    }

    if (impulse_damage == 0)
        return false;

    *damage = impulse_damage;
    *f50 = 6;

    f32 rate = 1.0f;
    const s8 level = getImpulseDamageLevel(impulse_damage);
    if (level < 0) {
        *f40 = 0;
        return false;
    }
    *f40 = sead::Mathi::min(level, 4);

    if (level >= 4) {
        *damage = actor->getMaxLife();
        *f54 = 30;
    } else if (getActorDamageParam()) {
        getDamageReactionFromDamageParam(&rate, f54, actor, "Impulse", sDamageSizeNames[level]);
        link = actor->getImpulseBaseProcLink();
        if (link && link->mFlags.isOn(2)) {
            if (*f54 == -1)
                *f54 = 15;
            rate = sead::Mathf::max(rate, 1.0f);
        }
        if (*f54 == -1) {
            *damage = 0;
            return false;
        }
    }

    link = actor->getImpulseBaseProcLink();
    if (link && link->mFlags.isOn(8))
        mDamageFlags.set(0x20);

    *damage = sead::Mathi::max(s32(rate * *damage), 1);
    *min_damage = 0;
    *f48 = 0;
    applyIceBreakDamageRatio(Impulse, damage, f48, min_damage, f50, f54);
    mDamageFlags.set(0x10);
    if (!checkDamageFlag1AtLevel(1))
        *damage = 0;
    *f40 = 1;
    return true;
}

// NON_MATCHING: link->mDamage is compared with 1 in the original, not with 0
s32 DamageMgr::getImpulse2Damage() {
    auto* actor = mActor;
    const s32 max_damage = m52();

    f32 ratio = 0.004f;
    if (auto* global = ksys::act::GlobalParameter::instance()) {
        if (auto* param = global->getGlobalParam())
            ratio = param->mImpulse2DamageRatio.ref();
    }

    const auto* param = getActorDamageParam();
    if (!param || (!param->mIsAcceptAtkImpulse.ref() && param->mIsCommonCalcImpuleDamage.ref())) {
        const auto* link = actor->getImpulseBaseProcLink();
        if (!link || link->mImpulse <= 0.0f)
            return 0;
        return sead::Mathi::clamp(s32(ratio * link->mImpulse), 1, max_damage);
    }

    const ksys::act::ImpulseBaseProcLink* link;
    s32 damage = 0;
    if (param->mIsAcceptAtkImpulse.ref()) {
        link = actor->getImpulseBaseProcLink();
        if (!link)
            return 0;
        damage = link->mDamage;
    } else {
        link = actor->getImpulseBaseProcLink();
        if (!link)
            return 0;
    }
    s32 atk_damage = damage;
    if (damage < 1) {
        if (link->_1c <= 0.0f)
            return 0;
        damage = 0;
        atk_damage = 1;
    }
    if (param->mIsAcceptAtkImpulse.ref() && link->mFlags.isOn(4))
        return atk_damage;

    if (param->mIsCommonCalcImpuleDamage.ref()) {
        return sead::Mathi::clamp(sead::Mathi::max(damage, s32(ratio * link->mImpulse)), 1,
                                  max_damage);
    }

    s32 impulse_damage;
    const f32 impulse = link->_1c;
    if (param->mImpulseThresholdLv4.ref() > 0.0f &&
        param->mImpulseThresholdLv4.ref() * mImpulseThresholdScale < impulse) {
        impulse_damage = 999999;
    } else if (param->mImpulseThresholdLv3.ref() > 0.0f &&
               param->mImpulseThresholdLv3.ref() * mImpulseThresholdScale < impulse) {
        impulse_damage = param->mImpulseDamageLv3.ref();
    } else if (param->mImpulseThresholdLv2.ref() > 0.0f &&
               param->mImpulseThresholdLv2.ref() * mImpulseThresholdScale < impulse) {
        impulse_damage = param->mImpulseDamageLv2.ref();
    } else if (param->mImpulseThresholdLv1.ref() > 0.0f &&
               param->mImpulseThresholdLv1.ref() * mImpulseThresholdScale < impulse) {
        impulse_damage = param->mImpulseDamageLv1.ref();
    } else if (param->mImpulseThresholdLv0.ref() > 0.0f &&
               param->mImpulseThresholdLv0.ref() * mImpulseThresholdScale < impulse) {
        impulse_damage = param->mImpulseDamageLv0.ref();
    } else {
        impulse_damage = 0;
    }
    return sead::Mathi::max(damage, impulse_damage);
}

bool DamageMgr::calcFallDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                               s32* f40) {
    auto* actor = mActor;
    if (!sead::IsDerivedFrom<DynamicActor>(actor))
        return false;

    const bool ragdoll_contact = hasRagdollContact(static_cast<DynamicActor*>(actor));
    if (!actorHasContactCollector(actor) && !ragdoll_contact)
        return false;

    if (_216.isOn(0x10)) {
        _216.reset(4);
        return false;
    }

    const bool ground_hit = isBgGroundHit(actor, false);
    if (!(ragdoll_contact | ground_hit)) {
        _216.reset(4);
        return false;
    }

    if (_216.isOn(4) || !actor->getParam())
        return false;

    const auto* param = actor->getParam()->getRes().mDamageParam;
    if (!param)
        return false;

    if (actor->get68f() && param->mFallDamageNoWaterDepth.ref() >= 0.0f &&
        param->mFallDamageNoWaterDepth.ref() < actor->getWaterDepthMaybe()) {
        return false;
    }

    const f32 height = mFallHighestPosY - actor->getMtx()(1, 3);
    const f32 start_height = param->mFallDamageStartHeight.ref();
    if (height < start_height)
        return false;

    const f32 high_start = param->mFallDamageHighStart.ref();
    s32 value;
    s32 reaction;
    if (high_start > 0.0f && high_start < height) {
        value = param->mFallDamageMin.ref() +
                s32((high_start - start_height) * param->mFallDamagePerMeter.ref()) +
                s32((height - high_start) * param->mFallDamageHighPerMeter.ref());
        reaction = 26;
    } else {
        value = param->mFallDamageMin.ref() +
                s32((height - start_height) * param->mFallDamagePerMeter.ref());
        reaction = 25;
    }

    *damage = value;
    *f54 = reaction;
    *f48 = 0;
    *min_damage = 0;
    *f50 = 15;
    *f40 = 4;
    _216.set(4);
    applyIceBreakDamageRatio(Fall, damage, f48, min_damage, f50, f54);
    return true;
}

void DamageMgr::onApplyDamage() {
    if (s32(getDamage()) <= 0)
        return;

    mCause =
        ksys::act::DamageCause(_216.isOn(0x80) ? DamageCause::Type::Fire : DamageCause::Type::None);

    if (mDamageType == Attack && mAttackInfoIdx >= 0) {
        if (auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&info->_d8, &accessor);
            if (accessor.getName() == "GuardianBeam")
                mCause.setAttackerType(DamageCause::AttackerType::GuardianBeam);
            if (getField50() == 4)
                mCause.setAttackerType(DamageCause::AttackerType::Bomb);
            if (ksys::act::isPlayerProfile(&info->_d8) ||
                info->attack_layer == ksys::phys::ContactLayer::SensorAttackPlayer) {
                mCause.setAttackerType(DamageCause::AttackerType::Player);
            } else if (ksys::act::hasTag(getAttacker(), ksys::act::tags::IsPressureObj)) {
                mCause.setAttackerType(DamageCause::AttackerType::PressureObj);
            }
        }
    }

    if (ksys::act::hasTag(getAttacker(), ksys::act::tags::IsPressureObj))
        mCause.setAttackerType(DamageCause::AttackerType::PressureObj);

    switch (getField50()) {
    case 9:
        mCause.setType(DamageCause::Type::Fire);
        break;
    case 10:
        mCause.setType(DamageCause::Type::Ice);
        break;
    case 11:
        if (_216.isOn(0x20))
            mCause.setType(DamageCause::Type::Thunder);
        else
            mCause.setType(DamageCause::Type::Electric);
        break;
    case 13:
        mCause.setType(DamageCause::Type::Poison);
        break;
    case 15:
        mCause.setType(DamageCause::Type::Fall);
        break;
    case 19:
        mCause.setType(DamageCause::Type::Hot);
        break;
    case 20:
        mCause.setType(DamageCause::Type::Cold);
        break;
    case 22:
        mCause.setType(DamageCause::Type::Drown);
        break;
    default:
        break;
    }

    switch (getField54()) {
    case 18:
    case 33:
        mCause.setType(DamageCause::Type::Fire);
        break;
    case 3:
        mCause.setType(DamageCause::Type::Ice);
        break;
    case 4:
        mCause.setType(DamageCause::Type::Electric);
        break;
    case 32:
        mCause.setType(DamageCause::Type::Drown);
        break;
    default:
        break;
    }

    if (mDamageType == Attack) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(getAttacker(), &accessor);
        if (accessor.getName() == "Explode")
            mCause.setType(DamageCause::Type::Thunder);
    }
}

void DamageMgr::applyAttackInfoStateChangeDamage() {
    s32 damage = 0;
    s32 f48;
    s32 min_damage = 0;
    s32 f50 = -1;
    s32 f54 = -1;
    s32 f40 = 0;
    if (!checkAttackInfoStateChange(&damage, &f48, &min_damage, &f50, &f54, &f40)) {
        damage = 0;
        min_damage = 0;
        f50 = -1;
        f54 = -1;
        f40 = 0;
    }
    applyDamageOfType(AttackGuarded, 1, true, damage, 0, min_damage, f50, f54, f40);
    mAttackHadNoEffectReceiver.reset();
}

// NON_MATCHING: order of two instructions
bool DamageMgr::checkAttackInfoStateChange(s32* damage, s32* f48, s32* min_damage, s32* f50,
                                           s32* f54, s32* f40) {
    auto* actor = mActor;
    if (mAttackJustGuardedReceiver.isReceived()) {
        *f50 = 8;
        *f54 = 7;
        *damage = 0;
        *min_damage = 0;
        *f40 = 4;
        mAttackJustGuardedReceiver.reset();
        mAttackGuardedReceiver.reset();
        if (!hasAttackInfo(actor))
            _218.set(0x20);
        return true;
    }

    if (!hasAttackInfo(actor)) {
        if (!mAttackGuardedReceiver.isReceived())
            return false;
    } else if (auto* info = getAttackInfo(actor, 0)) {
        if (mAttackHadNoEffectReceiver.isReceived() &&
            mAttackHadNoEffectReceiver.mPayload.getData() == info->target) {
            return false;
        }

        if (info->flags & 2) {
            if (mAttackGuardedReceiver.isReceived()) {
                mAttackGuardedReceiver.reset();
                *f50 = 8;
                *f54 = 8;
                *damage = 0;
                *min_damage = 0;
                *f40 = 0;
                return true;
            }
            *f50 = 8;
            *f54 = 7;
            *damage = 0;
            *min_damage = 0;
            *f40 = 0;
            return true;
        }

        if (!mAttackGuardedReceiver.isReceived())
            return false;
        mAttackGuardedReceiver.reset();
        if (info->flags & 1) {
            *f50 = 8;
            *f54 = 6;
            *damage = 0;
            *min_damage = 0;
            *f40 = 0;
            return true;
        }
        return false;
    } else if (!mAttackGuardedReceiver.isReceived()) {
        return false;
    }

    mAttackGuardedReceiver.reset();
    *f50 = 8;
    *f54 = 6;
    *damage = 0;
    *min_damage = 0;
    *f40 = 1;
    _218.set(0x10);
    return true;
}

SensorAttackInfo* DamageMgr::getCurrentAttackInfo() const {
    if (mAttackInfoIdx < 0)
        return nullptr;
    return getSensorAttackInfo(mActor, mAttackInfoIdx);
}

SensorAttackInfo* DamageMgr::getStatusAttackInfo() const {
    if (!_216.isOn(0x100))
        return nullptr;
    if (mStatusAttackInfoIdx < 0)
        return nullptr;
    return getSensorAttackInfo(mActor, mStatusAttackInfoIdx);
}

bool DamageMgr::isSlowTime() {
    if (DamageManagerBase::isSlowTime())
        return true;

    SensorAttackInfo* info = nullptr;
    switch (mDamageType) {
    case Attack:
        if (mAttackInfoIdx < 0)
            return false;
        info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        break;
    case Status:
        info = getStatusAttackInfo();
        break;
    default:
        return false;
    }
    return info && info->hasAttackAttr(0x4000000);
}

bool DamageMgr::getDamageDirNormalized(sead::Vector3f* dir) {
    if (mDamageType == Requested && _216.isOn(0x40)) {
        *dir = mRequestedDamageImpulse;
        dir->normalize();
        return true;
    }
    return DamageManagerBase::getDamageDirNormalized(dir);
}

bool DamageMgr::getDamageDirection(sead::Vector3f* dir) {
    if (mDamageType == Requested && _216.isOn(0x40)) {
        *dir = mRequestedDamageImpulse;
        dir->normalize();
        return true;
    }
    return DamageManagerBase::getDamageDirection(dir);
}

bool DamageMgr::getDamageDir(sead::Vector3f* dir) {
    switch (mDamageType) {
    case Attack:
    case AttackInStasis: {
        if (mAttackInfoIdx < 0)
            return false;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        if (!info)
            return false;
        *dir = info->normal;
        return true;
    }
    case Impulse:
    case ImpulseInStasis: {
        auto* link = mActor->getImpulseBaseProcLink();
        *dir = link == nullptr ? sead::Vector3f::ez : link->mDirection;
        return true;
    }
    case Environment:
        if (mWindDirectionMaybe.squaredLength() > 0.0f) {
            *dir = mWindDirectionMaybe;
        } else {
            mActor->getMtx().getBase(*dir, 2);
            dir->normalize();
            *dir *= -1.0f;
        }
        return true;
    case AttackGuarded: {
        if (!hasAttackInfo(mActor)) {
            if (!_218.isOn(0x30))
                return false;
            *dir = -mActor->getVelocity();
            dir->normalize();
            return true;
        }
        auto* info = getAttackInfo(mActor, 0);
        if (!info)
            return false;
        *dir = info->normal;
        return true;
    }
    case Status: {
        auto* info = getStatusAttackInfo();
        if (!info)
            return false;
        *dir = info->normal;
        return true;
    }
    case Requested:
        if (!_216.isOn(0x40))
            return false;
        *dir = mRequestedDamageImpulse;
        dir->normalize();
        return true;
    case Stasis:
        *dir = mStasisDamageDir;
        return true;
    default:
        return false;
    }
}

// NON_MATCHING: instruction order
bool DamageMgr::getHitDirection(sead::Vector3f* dir) {
    switch (mDamageType) {
    case Attack:
    case AttackInStasis: {
        if (mAttackInfoIdx < 0)
            return false;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        if (!info)
            return false;
        *dir = info->direction;
        return true;
    }
    case Impulse:
    case ImpulseInStasis: {
        auto* link = mActor->getImpulseBaseProcLink();
        *dir = link == nullptr ? sead::Vector3f::ez : link->mDirection;
        return true;
    }
    case Environment:
        if (mWindDirectionMaybe.squaredLength() > 0.0f)
            *dir = mWindDirectionMaybe;
        else
            *dir = -mActor->getMtx().getBase(2);
        return true;
    case AttackGuarded: {
        if (!hasAttackInfo(mActor)) {
            if (!_218.isOn(0x30))
                return false;
            *dir = -mActor->getVelocity();
            dir->normalize();
            return true;
        }
        auto* info = getAttackInfo(mActor, 0);
        if (!info)
            return false;
        *dir = info->normal;
        dir->normalize();
        return true;
    }
    case Status: {
        auto* info = getStatusAttackInfo();
        if (!info)
            return false;
        *dir = info->direction;
        return true;
    }
    case Stasis:
        *dir = mStasisHitDir;
        return true;
    default:
        return false;
    }
}

bool DamageMgr::getDamageImpulse(sead::Vector3f* impulse) {
    switch (mDamageType) {
    case Attack:
    case AttackInStasis: {
        if (mAttackInfoIdx < 0)
            return false;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        if (!info)
            return false;
        *impulse = info->impulse;
        return true;
    }
    case Impulse:
    case ImpulseInStasis: {
        auto* link = mActor->getImpulseBaseProcLink();
        *impulse = link == nullptr ? sead::Vector3f::ez : link->mDirection;
        link = mActor->getImpulseBaseProcLink();
        *impulse *= link ? link->mImpulse : 0.0f;
        return true;
    }
    case Environment:
        if (getField54() == 0x14)
            *impulse = mWindDirectionMaybe * 2400.0f;
        else
            *impulse = sead::Vector3f::zero;
        return true;
    case AttackGuarded: {
        if (!hasAttackInfo(mActor)) {
            if (_218.isOn(0x20)) {
                *impulse = -mActor->getVelocity();
                impulse->normalize();
                *impulse *= 1800.0f;
                return true;
            }
            if (_218.isOn(0x10)) {
                *impulse = -mActor->getVelocity();
                impulse->normalize();
                *impulse *= 600.0f;
                return true;
            }
            return false;
        }
        auto* info = getAttackInfo(mActor, 0);
        if (!info)
            return false;
        if (info->flags & 2) {
            *impulse = info->normal;
            *impulse *= 1800.0f;
            return true;
        }
        if (info->flags & 1) {
            *impulse = info->normal;
            *impulse *= 600.0f;
            return true;
        }
        return false;
    }
    case Status: {
        auto* info = getStatusAttackInfo();
        if (!info)
            return false;
        *impulse = info->impulse;
        return true;
    }
    case Requested:
        if (!_216.isOn(0x40))
            return false;
        *impulse = mRequestedDamageImpulse;
        return true;
    case Stasis:
        *impulse = mStasisDamageImpulse;
        return true;
    default:
        return false;
    }
}

bool DamageMgr::getAttackSourceMtx(sead::Matrix34f* mtx) {
    switch (mDamageType) {
    case Attack: {
        if (mAttackInfoIdx < 0)
            return false;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        if (!info)
            return false;
        *mtx = info->attacker_mtx;
        return true;
    }
    case AttackGuarded: {
        if (!hasAttackInfo(mActor))
            return false;
        auto* info = getAttackInfo(mActor, 0);
        if (!info)
            return false;
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->target, &accessor);
        *mtx = accessor.getActorMtx();
        return true;
    }
    case Impulse: {
        auto* link = mActor->getImpulseBaseProcLink();
        *mtx = link == nullptr ? sead::Matrix34f::ident : link->mMtx;
        return true;
    }
    case Status: {
        auto* info = getStatusAttackInfo();
        if (!info)
            return false;
        *mtx = info->attacker_mtx;
        return true;
    }
    default:
        *mtx = sead::Matrix34f::ident;
        return false;
    }
}

// NON_MATCHING: the call of getDummyBaseProcLink is a tail call in the original
ksys::act::BaseProcLink* DamageMgr::getAttacker() {
    switch (mDamageType) {
    case Attack:
    case AttackInStasis: {
        if (mAttackInfoIdx < 0)
            break;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        if (!info)
            break;
        return &info->_d8;
    }
    case Impulse:
    case ImpulseInStasis: {
        auto* link = mActor->getImpulseBaseProcLink();
        if (!link)
            break;
        return link;
    }
    case AttackGuarded: {
        if (!hasAttackInfo(mActor))
            break;
        auto* info = getAttackInfo(mActor, 0);
        if (!info)
            break;
        return &info->target;
    }
    case Status: {
        auto* info = getStatusAttackInfo();
        if (!info)
            break;
        return &info->_d8;
    }
    default:
        break;
    }
    return &ksys::act::getDummyBaseProcLink();
}

// NON_MATCHING: the call of getDummyBaseProcLink is a tail call in the original
ksys::act::BaseProcLink* DamageMgr::getDamageSourceProcLink() {
    switch (mDamageType) {
    case Attack:
    case AttackInStasis: {
        if (mAttackInfoIdx < 0)
            break;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        if (!info)
            break;
        return &info->_e8;
    }
    case Impulse:
    case ImpulseInStasis: {
        auto* link = mActor->getImpulseBaseProcLink();
        if (!link)
            break;
        return link;
    }
    case AttackGuarded: {
        if (!hasAttackInfo(mActor))
            break;
        auto* info = getAttackInfo(mActor, 0);
        if (!info)
            break;
        return &info->target;
    }
    case Status: {
        auto* info = getStatusAttackInfo();
        if (!info)
            break;
        return &info->_e8;
    }
    default:
        break;
    }
    return &ksys::act::getDummyBaseProcLink();
}

// NON_MATCHING: the code of the two cases is not merged in the original
const ksys::phys::MaterialMask* DamageMgr::tgSensorMaterialOnHitMaybe() {
    switch (mDamageType) {
    case Attack: {
        if (mAttackInfoIdx < 0)
            return nullptr;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        return info == nullptr ? nullptr : &info->material_b;
    }
    case Status: {
        if (!_216.isOn(0x100))
            return nullptr;
        if (mStatusAttackInfoIdx < 0)
            return nullptr;
        auto* info = getSensorAttackInfo(mActor, mStatusAttackInfoIdx);
        return info == nullptr ? nullptr : &info->material_b;
    }
    default:
        return nullptr;
    }
}

// NON_MATCHING: the code of the two cases is not merged in the original
const ksys::phys::MaterialMask* DamageMgr::getAttackOtherMaterialMask() {
    switch (mDamageType) {
    case Attack: {
        if (mAttackInfoIdx < 0)
            return nullptr;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        return info == nullptr ? nullptr : &info->material_a;
    }
    case Status: {
        if (!_216.isOn(0x100))
            return nullptr;
        if (mStatusAttackInfoIdx < 0)
            return nullptr;
        auto* info = getSensorAttackInfo(mActor, mStatusAttackInfoIdx);
        return info == nullptr ? nullptr : &info->material_a;
    }
    default:
        return nullptr;
    }
}

// NON_MATCHING: two stores are paired in the original
bool DamageMgr::getPosition(sead::Vector3f* pos) {
    mActor->getMtx().getTranslation(*pos);

    switch (mDamageType) {
    case Attack:
    case AttackInStasis: {
        if (mAttackInfoIdx < 0)
            return false;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        if (!info)
            return false;
        *pos = info->pos;
        return true;
    }
    case Impulse:
    case ImpulseInStasis: {
        auto* link = mActor->getImpulseBaseProcLink();
        *pos = link == nullptr ? sead::Vector3f::zero : link->mPos;
        return true;
    }
    case Environment:
        mActor->getMtx().getTranslation(*pos);
        if (mWindDirectionMaybe.squaredLength() > 0.0f)
            *pos -= mWindDirectionMaybe * 0.4f;
        return true;
    case AttackGuarded: {
        if (!hasAttackInfo(mActor)) {
            if (_218.isOn(0x30)) {
                mActor->getMtx().getTranslation(*pos);
                *pos -= mActor->getVelocity();
            }
            return false;
        }
        auto* info = getAttackInfo(mActor, 0);
        if (!info)
            return false;
        *pos = info->pos;
        return true;
    }
    case Status: {
        auto* info = getStatusAttackInfo();
        if (!info)
            return false;
        *pos = info->pos;
        return true;
    }
    case Stasis:
        *pos = mStasisDamagePos;
        return true;
    default:
        return false;
    }
}

bool DamageMgr::getAttackInfoFlagFC() {
    SensorAttackInfo* info;
    switch (mDamageType) {
    case Attack:
        if (mAttackInfoIdx < 0)
            return false;
        info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        return info && info->_fc.isOn(1);
    case Status:
        info = getStatusAttackInfo();
        return info && info->_fc.isOn(1);
    default:
        return false;
    }
    return info && info->_fc.isOn(1);
}

bool DamageMgr::getAttackDirType(s32* type) {
    *type = -1;

    SensorAttackInfo* info;
    switch (mDamageType) {
    case Attack:
        if (mAttackInfoIdx < 0)
            return false;
        info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        break;
    case Status:
        info = getStatusAttackInfo();
        break;
    default:
        return false;
    }
    if (!info)
        return false;
    *type = info->dir_type;
    return true;
}

ksys::phys::RigidBody* DamageMgr::getDamageRigidBody() {
    SensorAttackInfo* info;
    switch (mDamageType) {
    case Attack:
        if (mAttackInfoIdx < 0)
            return nullptr;
        info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        return info ? info->body : nullptr;
    case Status:
        info = getStatusAttackInfo();
        return info ? info->body : nullptr;
    case Impulse: {
        auto* link = mActor->getImpulseBaseProcLink();
        return link ? link->mBody : nullptr;
    }
    default:
        return nullptr;
    }
}

bool DamageMgr::isDamageSourceObjectMaybe(const ksys::phys::RigidBody* body) {
    auto* damage_body = getDamageRigidBody();
    return damage_body && damage_body == body;
}

void DamageMgr::handleDamageForPlayer(u32* a2, u32* a3, u32* a4, u32* a5, u32* a6) {
    DamageManagerBase::handleDamageForPlayer(a2, a3, a4, a5, a6);

    auto* request = sead::DynamicCast<Struct20_2>(mStruct20_b);
    if (!request)
        return;

    mDamageFlags.set(request->mField_1C);
    setFlag216(0x40, request->mField_30);
    mRequestedDamageImpulse = request->mField_20 * request->mField_2C;
}

s32 DamageMgr::getDamageReactionTypeFromAttack(SensorAttackInfo* info) {
    if (info->hasAttackType(1))
        return 0;
    if (info->hasAttackType(2))
        return 1;
    if (info->hasAttackType(4))
        return 2;
    if (info->hasAttackType(8))
        return 3;
    if (info->hasAttackType(0x2000))
        return 5;
    if (info->hasAttackType(0x10))
        return 4;
    if (info->hasAttackType(0x400))
        return 14;
    if (info->hasAttackType(0x1000))
        return 16;
    if (info->hasAttackType(0x8000))
        return 7;
    if (info->hasAttackType(0x10000))
        return 17;
    if (info->hasAttackType(0x800))
        return getElementAttackReactionType(info);
    return -1;
}

bool DamageMgr::isReactionOnlyAttack(SensorAttackInfo* info) {
    auto* dynamic_actor = sead::DynamicCast<DynamicActor>(mActor);
    if (dynamic_actor && (dynamic_actor->hasElementState(DamageStatus::Ice) ||
                          dynamic_actor->hasElementState(DamageStatus::Electric))) {
        return false;
    }

    if (info->hasAttackAttr(0x80000000)) {
        auto* player = sead::DynamicCast<PlayerBase>(mActor);
        if (!player || !player->isDarukProtectionEnabled())
            return false;
    }
    if (info->hasAttackAttr(8))
        return false;

    if (info->flags & 1)
        return true;
    return info->flags & 2;
}

bool isSilentKillAttack(ksys::act::Actor* actor, SensorAttackInfo* info) {
    if (!isAttClientEnabled(actor, "SleepSilentKill") &&
        !isAttClientEnabled(actor, "AwakeSilentKill")) {
        return false;
    }
    if (!info->hasAttackAttr(0x80000))
        return false;
    return isSilentKillable(&info->_d8, actor) || canSilentKillFromLink(&info->_d8, actor);
}

// NON_MATCHING: order of two instructions
void calcAttackDamageFromImpactMaybe(s32* damage, s32* f48, s32* reaction, ksys::act::Actor* actor,
                                     SensorAttackInfo* info) {
    sead::SafeString attack_type;
    getAttackTypeName(info, &attack_type);
    sead::SafeString impact_size;
    getImpactSizeName(info, &impact_size);

    f32 damage_rate = 0.0f;
    if (!getDamageReactionFromDamageParam(&damage_rate, reaction, actor, attack_type,
                                          impact_size)) {
        *damage = 0;
        *f48 = 0;
        *reaction = -1;
        return;
    }

    const bool has_min_rate = info->hasAttackAttr(0x10000000);
    f32 rate = damage_rate;
    if (has_min_rate && rate < 1.0f) {
        rate = 1.0f;
    } else if (rate > 1.0f) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->_e8, &accessor);
        if (Weapon::isWeakBreaker(accessor))
            rate = 1.0f;
    }

    *damage = rate * info->power;
    if (rate > 0.0f && info->power >= 1 && *damage == 0)
        *damage = 1;
    *f48 = info->_ac;
    if (*reaction == -1 && info->hasAttackAttr(0x10000000))
        *reaction = 15;
}

// NON_MATCHING: the code for the bone matrix and for the actor matrix is partly shared in the
// original
bool DamageMgr::getWeakPointTransform(sead::Vector3f* pos, sead::Vector3f* calc_offset,
                                      sead::Vector3f* offset, const ksys::res::DamageParam* param,
                                      s32 idx) {
    auto* actor = mActor;
    const sead::SafeString* bone_name;
    const sead::Vector3f* param_calc_offset;
    const sead::Vector3f* param_offset;
    switch (idx) {
    case 0:
        bone_name = &param->mWeakPointBone.ref();
        param_calc_offset = &param->mWeakPointCalcOffset.ref();
        param_offset = &param->mWeakPointOffset.ref();
        break;
    case 1:
        bone_name = &param->mWeakPointBone2.ref();
        param_calc_offset = &param->mWeakPointCalcOffset2.ref();
        param_offset = &param->mWeakPointOffset2.ref();
        break;
    default:
        return false;
    }

    if (!bone_name->isEmpty() && actor->getModel()) {
        const auto key = actor->getModel()->searchBone(*bone_name);
        if (key.isValid()) {
            sead::Matrix34f mtx;
            actor->getModel()
                ->getUnits()
                .unsafeAt(key.model_unit_index)
                ->mModelUnit->getBoneWorldMatrix(&mtx, key.bone_index);
            mtx.getTranslation(*pos);
            *calc_offset = *param_calc_offset;
            calc_offset->rotate(mtx);
            *offset = *param_offset;
            offset->rotate(mtx);
        } else {
            const auto& mtx = actor->getMtx();
            mtx.getTranslation(*pos);
            *calc_offset = *param_calc_offset;
            calc_offset->rotate(mtx);
            *offset = *param_offset;
            offset->rotate(mtx);
        }
        return true;
    }

    actor->getMtx().getTranslation(*pos);
    *calc_offset = *param_calc_offset;
    calc_offset->rotate(actor->getMtx());
    *offset = *param_offset;
    offset->rotate(actor->getMtx());
    return true;
}

void DamageMgr::applyIceBreakDamageRatio(s32 type, s32* damage, s32* f48, s32* min_damage, s32* f50,
                                         s32* f54) {
    if (type == Environment || *f54 == -1)
        return;

    auto* actor = sead::DynamicCast<DynamicActor>(mActor);
    if (!actor)
        return;

    if (actor->hasElementState(DamageStatus::Electric) && actor->isElecCancelableByAtk())
        actor->clearElementState(DamageStatus::Electric);

    if (type == Attack) {
        if (mAttackInfoIdx < 0)
            return;
        auto* info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        if (!info || !info->hasAttackType(0x1b01f))
            return;
    }

    if (!isIceBreakableByAtk())
        return;

    *damage = actor->getIceBreakDamageRatio() * *damage;
    if (*f54 <= 22)
        *f54 = 23;
    actor->clearElementState(DamageStatus::Ice);
}

// NON_MATCHING: the accessor is destroyed separately for every return in the original
bool DamageMgr::shouldIgnoreAttackFrom(ksys::act::BaseProcLink* attacker) {
    auto* param = getActorDamageParam();
    if (!(mResistThunder >= 1.0f)) {
        if (!param)
            return false;
        if (param->mLightningAffect.ref())
            return false;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(attacker, &accessor);
    if (accessor.getName() == "Explode")
        return true;
    return false;
}

s8 DamageMgr::getImpulseDamageLevel(s32 damage) {
    auto* actor = mActor;
    const auto* param = getActorDamageParam();
    s8 level;
    if (!param || (!param->mIsAcceptAtkImpulse.ref() && param->mIsCommonCalcImpuleDamage.ref())) {
        level = getCommonImpulseDamageLevel(damage);
    } else {
        if (param->mIsAcceptAtkImpulse.ref()) {
            if (const auto* link = actor->getImpulseBaseProcLink()) {
                level = link->mDamageLevel;
                if (level < 0)
                    level = 0;
                if (link->mFlags.isOn(4))
                    return level;
            } else {
                level = 0;
            }
        } else {
            level = -1;
        }

        const s32 atk_level = level;
        s32 impulse_level;
        if (param->mIsCommonCalcImpuleDamage.ref()) {
            impulse_level = getCommonImpulseDamageLevel(damage);
        } else {
            const auto* link = actor->getImpulseBaseProcLink();
            const f32 impulse = link ? link->_1c : 0.0f;
            if (param->mImpulseThresholdLv4.ref() > 0.0f &&
                param->mImpulseThresholdLv4.ref() * mImpulseThresholdScale < impulse) {
                impulse_level = 4;
            } else if (param->mImpulseThresholdLv3.ref() > 0.0f &&
                       param->mImpulseThresholdLv3.ref() * mImpulseThresholdScale < impulse) {
                impulse_level = 3;
            } else if (param->mImpulseThresholdLv2.ref() > 0.0f &&
                       param->mImpulseThresholdLv2.ref() * mImpulseThresholdScale < impulse) {
                impulse_level = 2;
            } else if (param->mImpulseThresholdLv1.ref() > 0.0f &&
                       param->mImpulseThresholdLv1.ref() * mImpulseThresholdScale < impulse) {
                impulse_level = 1;
            } else if (param->mImpulseThresholdLv0.ref() > 0.0f &&
                       param->mImpulseThresholdLv0.ref() * mImpulseThresholdScale < impulse) {
                impulse_level = 0;
            } else {
                impulse_level = -1;
            }
        }
        return sead::Mathi::max(atk_level, impulse_level);
    }
    return level;
}

bool getDamageReactionFromDamageParam(f32* rate, s32* reaction, ksys::act::Actor* actor,
                                      const sead::SafeString& attack_type,
                                      const sead::SafeString& impact_size) {
    if (!actor->getParam())
        return false;
    auto* param = actor->getParam()->getRes().mDamageParam;
    if (!param)
        return false;

    if (impact_size == "SuperBlow") {
        *rate = param->getDamageRate(attack_type);
        *reaction = 27;
        return true;
    }

    const sead::SafeString& name = param->getDamageReaction(attack_type, impact_size);
    *rate = param->getDamageRate(attack_type);

    if (name == "即死")
        *reaction = 30;
    else if (name == "吹っ飛び")
        *reaction = 22;
    else if (name == "大ダメージ")
        *reaction = 21;
    else if (name == "中ダメージ")
        *reaction = 17;
    else if (name == "通常ダメージ")
        *reaction = 15;
    else if (name == "小ダメージ")
        *reaction = 5;
    else if (name == "無反応")
        *reaction = 2;
    else if (name == "完全無反応")
        *reaction = 1;
    else
        *reaction = -1;
    return true;
}

bool DamageMgr::isIceBreakableByAtk() {
    auto* actor = sead::DynamicCast<DynamicActor>(mActor);
    if (!actor || actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_40))
        return false;
    return actor->hasElementState(DamageStatus::Ice) && actor->isIceBreakableByAtk();
}

s32 DamageMgr::getElementAttackReactionType(SensorAttackInfo* info) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->_e8, &accessor);

    auto* chemical = mActor->getChemicalStuff();
    if (!chemical || !mActor->getParam())
        return -1;
    const auto* param = mActor->getParam()->getRes().mDamageParam;
    if (!param)
        return -1;

    switch (accessor.sub_7100D131D0(-1)) {
    case 2:
        return param->mBurnable.ref() ? 9 : -1;
    case 1:
    case 6: {
        auto* actor = sead::DynamicCast<CombatActor>(mActor);
        if (actor && actor->hasElementState(DamageStatus::Ice))
            return -1;
        return param->mIceable.ref() ? 10 : -1;
    }
    default:
        if (param->mElectricable.ref() && accessor.getChemicalVoltage() > chemical->getVoltage())
            return 11;
        return 6;
    }
}

s32 DamageMgr::getAttackChemicalLinkIndexMaybe() {
    SensorAttackInfo* info;
    switch (mDamageType) {
    case Attack:
    case AttackInStasis:
        if (mAttackInfoIdx < 0)
            return -1;
        info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        return info ? info->_f8 : -1;
    case Status:
        if (!_216.isOn(0x100))
            return -1;
        if (mAttackInfoIdx < 0)
            return -1;
        info = getSensorAttackInfo(mActor, mAttackInfoIdx);
        return info ? info->_f8 : -1;
    default:
        return -1;
    }
}

void DamageMgr::setImpulseThresholdScale(f32 scale) {
    auto* param = getActorDamageParam();
    if (!param || param->mIsCommonCalcImpuleDamage.ref())
        return;

    mImpulseThresholdScale = scale;
    updateMaxImpulseFromDamageParam();
}

void DamageMgr::accumulateStasisBlowVelocity(const sead::Vector3f& velocity,
                                             const sead::Vector3f& pos, bool is_attack, bool a4,
                                             bool a5, s32 attack_type) {
    if (!mStasisDamageRecords) {
        mStasisDamageRecords = StasisMgr::instance()->getStasisDamageRecordByActor(mActor);
        if (!mStasisDamageRecords)
            return;
    }
    mStasisDamageRecords->accumulateBlowVelocity(mActor, velocity, pos, is_attack, a4, a5,
                                                 attack_type);
}

bool DamageMgr::hasStasisDamageQueued() const {
    return mHasStasisDamage && mStasisDamageRecords && mStasisDamageRecords->getNumRecords() > 0;
}

s32 DamageMgr::getLastStasisDamageAmount() const {
    return mStasisDamageRecords->getLastRecord().damage;
}

s32 DamageMgr::getLastStasisDamageReactionType() const {
    return mStasisDamageRecords->getLastRecord()._14;
}

s32 DamageMgr::getLastStasisDamageField50() const {
    return mStasisDamageRecords->getLastRecord()._10;
}

bool DamageMgr::checkQueuedStasisDamageFlag(s32 flag) const {
    return mStasisDamageRecords->getLastRecord().flags.isOnBit(flag);
}

bool DamageMgr::handleMessage(const ksys::Message& message) {
    if (mAttackJustGuardedReceiver.receive(message))
        return true;
    if (mAttackGuardedReceiver.receive(message))
        return true;
    return mAttackHadNoEffectReceiver.receive(message);
}

s32 DamageMgr::getDamageFromTypeIndex(s32 type) {
    if (mDamageFlags.isOnBit(4))
        return 1;
    return DamageManagerBase::getDamageFromTypeIndex(type);
}

s32 DamageMgr::getStasisDamageRecordCount() const {
    return mStasisDamageRecords ? mStasisDamageRecords->getNumRecords() : 0;
}

f32 DamageMgr::getStasisBlowPowerRatio() {
    return mStasisDamageRecords ? mStasisDamageRecords->getBlowPowerRatio(mActor) : 0.0f;
}

bool DamageMgr::getStasisBlowVelocity(sead::Vector3f* velocity) {
    if (!mStasisDamageRecords)
        return false;
    if (!mStasisDamageRecords->hasBlowVelocity())
        return false;
    *velocity = mStasisDamageRecords->getBlowVelocity();
    return true;
}

static bool isBogOrLavaStatus(s32 status) {
    constexpr u32 cStatuses = 1 << DamageStatus::PoisonBog | 1 << DamageStatus::ColdWater |
                              1 << DamageStatus::HotWater | 1 << DamageStatus::Lava;
    return (1 << status & cStatuses) != 0;
}

// NON_MATCHING: instruction order in the code for curses
void DamageMgr::applyRequestedDamage(const StatusDamage& status_damage) {
    if (mDisabledDamageTypes.isOnBit(Status) &&
        !status_damage.flags.isOn(StatusDamage::Continuous)) {
        return;
    }
    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Alive) &&
        !status_damage.flags.isOn(StatusDamage::Metamorphosis)) {
        return;
    }

    if (status_damage.attack_attr.isOn(0x40))
        mDamageFlags.set(4);
    if (status_damage.flags.isOn(0x100))
        mDamageFlags.set(0x400000);

    switch (status_damage.status) {
    case DamageStatus::Burn:
        applyBurnDamage(status_damage);
        return;
    case DamageStatus::Ice:
        applyIceDamage(status_damage);
        return;
    case DamageStatus::Electric:
        applyElectricDamage(status_damage);
        return;
    case DamageStatus::Wet: {
        s32 reaction;
        if (status_damage.flags.isOn(StatusDamage::Critical))
            reaction = 29;
        else if (status_damage.flags.isOn(StatusDamage::Metamorphosis))
            reaction = 28;
        else
            reaction = 1;
        const s32 damage = getStatusDamageAmount(status_damage);
        if (applyDamageOfType(Status, 5, status_damage.flags.isOn(StatusDamage::Attack), damage, 0,
                              0, 22, reaction, 0)) {
            setStatusAttackInfo(status_damage);
        }
        return;
    }
    default:
        break;
    }

    if (isBogOrLavaStatus(status_damage.status)) {
        s32 reaction;
        s32 f50;
        if (status_damage.flags.isOn(StatusDamage::Critical)) {
            switch (status_damage.status) {
            case DamageStatus::PoisonBog:
                f50 = 13;
                break;
            case DamageStatus::ColdWater:
                f50 = 20;
                break;
            case DamageStatus::HotWater:
                f50 = 19;
                break;
            default:
                f50 = 22;
                break;
            }
            mDamageFlags.set(0x1000);
            reaction = 31;
        } else if (status_damage.status == DamageStatus::Lava) {
            const bool deep = status_damage.flags.isOn(StatusDamage::DeepLava);
            f50 = deep ? 21 : 9;
            reaction = deep ? 33 : 0;
        } else if (status_damage.flags.isOn(StatusDamage::DeepLava)) {
            f50 = 21;
            reaction = 30;
        } else {
            reaction = status_damage.flags.isOn(StatusDamage::Metamorphosis) ? 28 : 0;
            if (status_damage.status == DamageStatus::PoisonBog)
                f50 = 13;
            else if (status_damage.status == DamageStatus::ColdWater)
                f50 = 20;
            else if (status_damage.status == DamageStatus::HotWater)
                f50 = 19;
            else
                f50 = 22;
        }
        applyDamageOfType(Status, 5, false, getStatusDamageAmount(status_damage), 0, 0, f50,
                          reaction, 0);
    } else if (status_damage.status == DamageStatus::Hot ||
               status_damage.status == DamageStatus::Cold) {
        const s32 reaction = status_damage.flags.isOn(StatusDamage::Metamorphosis) ? 28 : 0;
        const s32 f50 = status_damage.status == DamageStatus::Cold ? 20 : 19;
        applyDamageOfType(Status, 5, false, getStatusDamageAmount(status_damage), 0, 0, f50,
                          reaction, 0);
    } else if (status_damage.status == DamageStatus::Curse) {
        const s32 reaction = status_damage.flags.isOn(StatusDamage::Metamorphosis) ? 28 : 0;
        applyDamageOfType(Status, 5, false, getStatusDamageAmount(status_damage), 0, 0, 17,
                          reaction, 0);
    }
}

inline s32 DamageMgr::getStatusDamageAmount(const StatusDamage& status_damage) const {
    s32 damage = status_damage.damage;
    if (mNoDamageTypes.isOnBit(Status) && !status_damage.flags.isOn(StatusDamage::Continuous))
        damage = 0;
    return damage;
}

inline void DamageMgr::setStatusAttackInfo(const StatusDamage& status_damage) {
    setFlag216(0x100, status_damage.flags.isOn(StatusDamage::Attack));
    if (status_damage.flags.isOn(StatusDamage::Attack))
        mStatusAttackInfoIdx = status_damage.attack_info_idx;
}

void DamageMgr::applyIceDamage(const StatusDamage& status_damage) {
    s32 reaction;
    if (status_damage.flags.isOn(StatusDamage::Critical)) {
        mDamageFlags.set(0x1000);
        reaction = 31;
    } else if (status_damage.flags.isOn(StatusDamage::Metamorphosis)) {
        reaction = 28;
    } else if (status_damage.flags.isOn(0x10)) {
        const auto* param = getActorDamageParam();
        if (!param || !param->mProofIceAtSmallDamage.ref())
            return;
        reaction = 15;
    } else {
        reaction = status_damage.flags.isOn(StatusDamage::Continuous) ? 0 : -1;
    }

    u32 damage = status_damage.damage;
    if (mNoDamageTypes.isOnBit(Status) && !status_damage.flags.isOn(StatusDamage::Continuous))
        damage = 0;
    if (reaction != -1) {
        if (applyDamageOfType(Status, 5, status_damage.flags.isOn(StatusDamage::Attack), damage, 0,
                              0, 10, reaction, 0)) {
            if (status_damage.flags.isOn(StatusDamage::Attack))
                _216.set(0x100);
            else
                _216.reset(0x100);
        }
        return;
    }

    u32 f50 = 10;
    u32 f54 = 3;
    u32 min_damage = 0;
    s32 f48 = 0;
    callDamageCallbacksForType(5, Status, &damage, &f48, &min_damage, &f50, &f54);
    mDamage += damage;
    if (mDamageType == -1) {
        mField_50 = f50;
        mDamageType = Status;
    }
    mField_54 = f54;
    setStatusAttackInfo(status_damage);
}

void DamageMgr::applyBurnDamage(const StatusDamage& status_damage) {
    bool update_type = true;
    s32 reaction;
    if (status_damage.flags.isOn(StatusDamage::Critical)) {
        mDamageFlags.set(0x1000);
        reaction = 31;
    } else if (status_damage.flags.isOn(StatusDamage::Metamorphosis)) {
        reaction = 28;
    } else if (status_damage.flags.isOn(0x10)) {
        const auto* param = getActorDamageParam();
        if (param && param->mProofBurnAtSmallDamage.ref())
            reaction = 15;
        else
            reaction = -1;
    } else if (status_damage.attack_attr.isOn(4)) {
        reaction = 22;
    } else if (status_damage.attack_attr.isOn(2)) {
        reaction = 21;
    } else if (status_damage.attack_attr.isOn(1)) {
        reaction = 17;
    } else if (status_damage.flags.isOn(StatusDamage::Continuous)) {
        reaction = 0;
    } else {
        update_type = mDamageType == -1;
        reaction = status_damage.flags.isOn(0x40) ? -1 : 18;
    }

    const s32 damage = getStatusDamageAmount(status_damage);
    const s32 prev_f50 = mField_50;
    const s32 prev_type = update_type ? -1 : mDamageType;
    const bool applied = applyDamageOfType(
        Status, 5, status_damage.flags.isOn(StatusDamage::Attack), damage, 0, 0, 9, reaction, 0);
    if (!update_type) {
        mField_50 = prev_f50;
        mDamageType = prev_type;
    } else if (applied) {
        setStatusAttackInfo(status_damage);
    }
}

void DamageMgr::applyElectricDamage(const StatusDamage& status_damage) {
    s32 reaction;
    if (status_damage.flags.isOn(StatusDamage::Critical)) {
        mDamageFlags.set(0x1000);
        reaction = 31;
    } else if (status_damage.flags.isOn(StatusDamage::Metamorphosis)) {
        reaction = 28;
    } else if (status_damage.flags.isOn(0x10)) {
        const auto* param = getActorDamageParam();
        if (!param || !param->mProofElecAtSmallDamage.ref())
            return;
        reaction = 15;
    } else if (status_damage.flags.isOn(StatusDamage::Continuous)) {
        reaction = 0;
    } else {
        reaction = -1;
        if (status_damage.flags.isOn(0x80)) {
            if (status_damage.attack_attr.isOn(4))
                reaction = 22;
            else if (status_damage.attack_attr.isOn(2))
                reaction = 21;
            else if (status_damage.attack_attr.isOn(1))
                reaction = 17;
        }
        if (reaction == -1)
            reaction = 4;
    }

    if (reaction == -1)
        return;

    if (reaction != 4) {
        s32 damage = status_damage.damage;
        if (mNoDamageTypes.isOnBit(Status) && !status_damage.flags.isOn(StatusDamage::Continuous))
            damage = 0;
        if (applyDamageOfType(Status, 5, status_damage.flags.isOn(StatusDamage::Attack), damage, 0,
                              0, 11, reaction, 0)) {
            setStatusAttackInfo(status_damage);
        }
        return;
    }

    u32 damage = status_damage.damage;
    u32 f50 = 11;
    mField_54 = 4;
    u32 f54 = 4;
    u32 min_damage = 0;
    s32 f48 = 0;
    callDamageCallbacksForType(5, Status, &damage, &f48, &min_damage, &f50, &f54);
    mDamage += damage;
    if (mDamageType == -1) {
        mField_50 = f50;
        mDamageType = Status;
    }
    mField_54 = f54;
    setFlag216(0x100, status_damage.flags.isOn(StatusDamage::Attack));
}

f32 getAttackerWeaponImpactScale(DamageManagerBase* damage_mgr) {
    auto* link = damage_mgr->getDamageSourceProcLink();
    if (link->hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        if (Weapon::isPikohan(accessor) || isOneHitObliterator(accessor, true))
            return 2.0f;
    }
    return 1.0f;
}

bool DamageMgr::checkDamageFlags(s32 flag) {
    return mDamageFlags.isOnBit(flag);
}

bool DamageMgr::sub_71006EE2B0() const {
    switch (mDamageType) {
    case 1:
    case 4:
    case 5:
    case 6:
        return true;
    default:
        return _218.isOn(0x30);
    }
}

}  // namespace uking::act
