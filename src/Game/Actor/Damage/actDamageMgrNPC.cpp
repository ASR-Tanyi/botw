#include "Game/Actor/Damage/actDamageMgrNPC.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actNPC.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actImpulseBaseProcLink.h"
#include "KingSystem/Mii/miiUMii.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"

namespace uking::act {

DamageMgrNPC::DamageMgrNPC(ksys::act::Actor* actor)
    : DamageManagerBase(actor), mWeaponHitNoDamageSender(actor) {}

// NON_MATCHING: the range check of f54 is compiled differently
void DamageMgrNPC::calcDamage() {
    // Requested damage is ignored.
    u32 request_damage = 0;
    u32 request_f48 = 0;
    u32 request_f50 = -1;
    u32 request_f54 = -1;
    u32 request_min_damage = 0;
    handleDamageForPlayer(&request_damage, &request_f48, &request_min_damage, &request_f50,
                          &request_f54);

    resetDamageInfo();
    mWindDirectionMaybe.set(0, 0, 0);
    if (mField_34)
        return;

    auto* param = mActor->getParam();
    if (param && param->getRes().mDamageParam && param->getRes().mDamageParam->mGustAffect.ref()) {
        auto* chemical = mActor->getChemicalStuff();
        if (chemical && chemical->checkFlagsBC(0x2000)) {
            mWindDirectionMaybe = chemical->get12c();
            if (addDamage(Gust, 0, 0, 0, 12, 20, 0))
                mDamageType = Gust;
        }
    }

    {
        s32 damage = 0, f48 = 0, min_damage = 0, f50 = -1, f54 = -1;
        if (calcAttackDamage(&damage, &f48, &min_damage, &f50, &f54)) {
            callDamageCallbacks(0, reinterpret_cast<u32*>(&damage), &f48,
                                reinterpret_cast<u32*>(&min_damage), reinterpret_cast<u32*>(&f50),
                                reinterpret_cast<u32*>(&f54), nullptr);

            if ((!checkDamageFlag32AtLevel(getDamageFromTypeIndex(f50)) ||
                 (f54 >= 9 && f54 <= 14)) &&
                damage <= 0) {
                auto* info = getSensorAttackInfo(mActor, 0);
                if (info && info->_e8.hasProcInCalcState())
                    mWeaponHitNoDamageSender.sendMessageToProcLink(&info->_e8, true);
            }

            if (addDamage(Attack, damage, f48, min_damage, f50, f54, 0))
                mDamageType = Attack;
        }
    }

    {
        s32 damage = 0, f48 = 0, min_damage = 0, f50 = -1, f54 = -1;
        const auto* link = mActor->getImpulseBaseProcLink();
        if (link && (link->_1c > 0.0f || link->mDamage >= 1)) {
            f50 = 6;
            f54 = 2;
            f48 = 0;
            min_damage = 0;
            callDamageCallbacks(2, reinterpret_cast<u32*>(&damage), &f48,
                                reinterpret_cast<u32*>(&min_damage), reinterpret_cast<u32*>(&f50),
                                reinterpret_cast<u32*>(&f54), nullptr);
            if (addDamage(Impulse, damage, f48, min_damage, f50, f54, 1))
                mDamageType = Impulse;
        }
    }

    callDamageCallbacks(0, reinterpret_cast<u32*>(&mDamage), &mField_48,
                        reinterpret_cast<u32*>(&mMinDmg), reinterpret_cast<u32*>(&mField_50),
                        reinterpret_cast<u32*>(&mField_54), nullptr);
}

bool DamageMgrNPC::calcAttackDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54) {
    auto* actor = mActor;
    if (!hasSensorAttackInfo(actor))
        return false;
    auto* info = getSensorAttackInfo(actor, 0);
    if (!info)
        return false;
    auto* npc = sead::DynamicCast<NPC>(actor);
    if (!npc)
        return false;

    if (npc->getUMii() && npc->getUMii()->getAge() == ksys::mii::UMii::Personal::Age_Child &&
        !ksys::act::isEnemyProfile(&info->_d8) && !ksys::act::isWolfOrBear(&info->_d8)) {
        return false;
    }

    if (info->hasAttackType(0x800))
        return false;

    const bool is_attacking = npc->getASList()->getCurrentASName(0, 0) == "Attack";
    const bool is_sitting =
        sead::SafeString(npc->getASList()->getASKeyString(59, true)) == "SitOnObject";

    s32 reaction = 15;
    if (npc->get_c74() == 1) {
        if (!is_attacking && !is_sitting && npc->isHoldingShield())
            reaction = 12;
    } else if (npc->get_c74() >= 2) {
        if (npc->getFlags().isOn(0x400)) {
            if (!ksys::act::isEnemyProfile(&info->_d8) && !ksys::act::isWolfOrBear(&info->_d8))
                return false;
        } else if (npc->getFlags().isOn(0x800)) {
            if (!ksys::act::isEnemyProfile(&info->_d8) && !ksys::act::isWolfOrBear(&info->_d8))
                return false;
            if (!is_attacking && npc->isHoldingShield())
                reaction = 12;
        }
    } else {
        reaction = npc->canGuardWithShield() ? 12 : 15;
    }

    if (info->hasAttackType(0x4000)) {
        *f50 = 18;
        *f54 = 27;
        *f48 = 9999;
        *damage = info->power;
    } else {
        *damage = 0;
        *f48 = 0;
        *min_damage = 0;
        *f50 = getDamageReactionTypeFromAttack(info);
        *f54 = reaction;
    }
    return true;
}

// NON_MATCHING: different tail merging
bool DamageMgrNPC::getDamageDir(sead::Vector3f* dir) {
    switch (mDamageType) {
    case Attack: {
        auto* info = getSensorAttackInfo(mActor, 0);
        if (!info)
            return false;
        *dir = info->normal;
        return true;
    }
    case Impulse: {
        auto* link = mActor->getImpulseBaseProcLink();
        *dir = link == nullptr ? sead::Vector3f::ez : link->mDirection;
        return true;
    }
    case Gust:
        if (mWindDirectionMaybe.squaredLength() > 0.0f)
            *dir = mWindDirectionMaybe;
        else
            *dir = -mActor->getMtx().getBase(2);
        return true;
    default:
        return false;
    }
}

bool DamageMgrNPC::getHitDirection(sead::Vector3f* dir) {
    switch (mDamageType) {
    case Attack:
        if (auto* info = getSensorAttackInfo(mActor, 0)) {
            *dir = info->direction;
            return true;
        }
        [[fallthrough]];
    case Gust:
        if (mWindDirectionMaybe.squaredLength() > 0.0f)
            *dir = mWindDirectionMaybe;
        else
            *dir = -mActor->getMtx().getBase(2);
        return true;
    case Impulse: {
        auto* link = mActor->getImpulseBaseProcLink();
        *dir = link == nullptr ? sead::Vector3f::ez : link->mDirection;
        return true;
    }
    default:
        return false;
    }
}

// NON_MATCHING: different tail merging; two stores are not paired in the original
bool DamageMgrNPC::getDamageImpulse(sead::Vector3f* impulse) {
    switch (mDamageType) {
    case Attack: {
        auto* info = getSensorAttackInfo(mActor, 0);
        if (!info)
            return false;
        *impulse = info->impulse;
        return true;
    }
    case Impulse: {
        auto* link = mActor->getImpulseBaseProcLink();
        *impulse = link == nullptr ? sead::Vector3f::ez : link->mDirection;
        link = mActor->getImpulseBaseProcLink();
        *impulse *= link ? link->mImpulse : 0.0f;
        return true;
    }
    case Gust:
        if (getField54() == 20)
            *impulse = mWindDirectionMaybe * 2400.0f;
        else
            *impulse = sead::Vector3f::zero;
        return true;
    default:
        return false;
    }
}

bool DamageMgrNPC::getAttackSourceMtx(sead::Matrix34f* mtx) {
    switch (mDamageType) {
    case Attack: {
        auto* info = getSensorAttackInfo(mActor, 0);
        if (!info)
            return false;
        *mtx = info->attacker_mtx;
        return true;
    }
    case Impulse: {
        auto* link = mActor->getImpulseBaseProcLink();
        *mtx = link == nullptr ? sead::Matrix34f::ident : link->mMtx;
        return true;
    }
    default:
        *mtx = sead::Matrix34f::ident;
        return false;
    }
}

// NON_MATCHING: the calls of getDummyBaseProcLink are tail calls in the original
ksys::act::BaseProcLink* DamageMgrNPC::getAttacker() {
    switch (mDamageType) {
    case Attack: {
        auto* info = getSensorAttackInfo(mActor, 0);
        return info ? &info->_d8 : &ksys::act::getDummyBaseProcLink();
    }
    case Impulse:
        if (auto* link = mActor->getImpulseBaseProcLink())
            return link;
        break;
    default:
        break;
    }
    return &ksys::act::getDummyBaseProcLink();
}

// NON_MATCHING: the calls of getDummyBaseProcLink are tail calls in the original
ksys::act::BaseProcLink* DamageMgrNPC::getDamageSourceProcLink() {
    switch (mDamageType) {
    case Attack: {
        auto* info = getSensorAttackInfo(mActor, 0);
        return info ? &info->_e8 : &ksys::act::getDummyBaseProcLink();
    }
    case Impulse:
        if (auto* link = mActor->getImpulseBaseProcLink())
            return link;
        break;
    default:
        break;
    }
    return &ksys::act::getDummyBaseProcLink();
}

const ksys::phys::MaterialMask* DamageMgrNPC::getAttackOtherMaterialMask() {
    if (mDamageType != Attack)
        return nullptr;
    auto* info = getSensorAttackInfo(mActor, 0);
    return info == nullptr ? nullptr : &info->material_a;
}

bool DamageMgrNPC::getPosition(sead::Vector3f* pos) {
    switch (mDamageType) {
    case Attack: {
        auto* info = getSensorAttackInfo(mActor, 0);
        if (!info)
            return false;
        *pos = info->pos;
        return true;
    }
    case Impulse: {
        auto* link = mActor->getImpulseBaseProcLink();
        *pos = link == nullptr ? sead::Vector3f::zero : link->mPos;
        return true;
    }
    case Gust:
        mActor->getMtx().getTranslation(*pos);
        if (mWindDirectionMaybe.squaredLength() > 0.0f)
            *pos -= mWindDirectionMaybe * 0.4f;
        return true;
    default:
        return false;
    }
}

bool DamageMgrNPC::getAttackInfoFlagFC() {
    if (mDamageType != Attack)
        return false;
    auto* info = getSensorAttackInfo(mActor, 0);
    return info && info->_fc.isOn(1);
}

bool DamageMgrNPC::getAttackDirType(s32* type) {
    *type = -1;
    if (mDamageType != Attack)
        return false;
    auto* info = getSensorAttackInfo(mActor, 0);
    if (!info)
        return false;
    *type = info->dir_type;
    return true;
}

s32 DamageMgrNPC::getDamageReactionTypeFromAttack(SensorAttackInfo* info) {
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
    return info->hasAttackType(0x10000) ? 17 : -1;
}

}  // namespace uking::act
