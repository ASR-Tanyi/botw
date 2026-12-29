#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actRagdollHelper.h"
#include "Game/Actor/actRideInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "Game/StasisMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actImpulseBaseProcLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace uking::act {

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
    mHasStasisDamage = false;
    mStatusAttackInfoIdx = -1;
    _218.makeAllZero();
    mDamageFlags.makeAllZero();
    mWindDirectionMaybe.set(0, 0, 0);
    _216.reset(0x1a2);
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
        if (!link || !(link->mImpulse > 0.0f))
            return 0;
        return sead::Mathi::clamp(s32(ratio * link->mImpulse), 1, max_damage);
    }

    const auto* link = actor->getImpulseBaseProcLink();
    if (!link)
        return 0;

    s32 damage = 0;
    if (param->mIsAcceptAtkImpulse.ref())
        damage = link->mDamage;
    if (damage < 1) {
        if (!(link->_1c > 0.0f))
            return 0;
        damage = 0;
    }
    if (param->mIsAcceptAtkImpulse.ref() && link->mFlags.isOn(4))
        return sead::Mathi::max(damage, 1);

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

bool DamageMgr::isIceBreakableByAtk() {
    auto* actor = sead::DynamicCast<DynamicActor>(mActor);
    if (!actor || actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_40))
        return false;
    return actor->hasElementState(DamageStatus::Ice) && actor->isIceBreakableByAtk();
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
