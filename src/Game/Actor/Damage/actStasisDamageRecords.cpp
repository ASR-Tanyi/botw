#include "Game/Actor/Damage/actStasisDamageRecords.h"
#include <gfx/seadColor.h>
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/StasisMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

static const sead::Color4f sNoDamageColor{0, 0, 0, 0};

StasisDamageRecords::StasisDamageRecords() = default;

void StasisDamageRecords::reset() {
    mRecords.clear();
    mPopTimer = 0;
    mNumAttacks = 0;
    mFlashTimer = -1.0f;
    mHasBlowVelocity = false;
    mIsBlowVelocityChanged = false;
    mBlowVelocity.set(0, 0, 0);
    mBlowPos.set(0, 0, 0);
}

f32 StasisDamageRecords::getBlowVelocityRatio(f32 mass) const {
    if (auto* player_info = PlayerInfo::instance()) {
        ksys::act::ActorLinkConstDataAccess player;
        ksys::act::acquireActor(&player_info->getPlayerLink(), &player);
        if (mass > 0.0f) {
            const f32 speed = mBlowVelocity.length();
            return speed / (mass * (PlayerBase::getStopTimerBlowSpeedLimit(player) * 30.0f));
        }
    }
    return 1.0f;
}

f32 StasisDamageRecords::getBlowPowerRatio(ksys::act::Actor* actor) const {
    const f32 mass = actor->getMass();
    f32 ratio;
    if (mHasBlowVelocity) {
        ratio = getBlowVelocityRatio(mass);
        ratio = sead::Mathf::min(1.0f, ratio);
    } else {
        ratio = f32(mRecords.size()) / f32(mRecords.capacity());
    }
    return sead::Mathf::max(0.01f, ratio);
}

f32 StasisDamageRecords::getBlowPowerRatio(
    const ksys::act::ActorLinkConstDataAccess& accessor) const {
    const f32 mass = accessor.getMass();
    f32 ratio;
    if (mHasBlowVelocity) {
        ratio = getBlowVelocityRatio(mass);
        ratio = sead::Mathf::min(1.0f, ratio);
    } else {
        ratio = f32(mRecords.size()) / f32(mRecords.capacity());
    }
    return sead::Mathf::max(0.01f, ratio);
}

bool StasisDamageRecords::push(DamageMgr* damage_mgr, ksys::act::Actor* actor) {
    Record* record = mRecords.emplaceBack();
    auto* model = actor->getModel();
    if (model)
        updateFlashColor(model, true);

    if (record) {
        record->reset();
        if (damage_mgr) {
            record->damage = damage_mgr->getDamage();
            record->min_damage = damage_mgr->getMinDmg();
            record->_8 = damage_mgr->getField48();
            record->_c = damage_mgr->getField40();
        }
    } else if (damage_mgr) {
        record = &mRecords.back();
        const s32 damage = damage_mgr->getDamage();
        const s32 min_damage = damage_mgr->getMinDmg();
        const s32 field48 = damage_mgr->getField48();
        const s32 field40 = damage_mgr->getField40();
        record->damage += damage;
        record->min_damage += min_damage;
        record->_8 = sead::Mathi::max(record->_8, field48);
        record->_c = sead::Mathi::max(record->_c, field40);
    }

    if (model) {
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setSpecialEffectA(
            model, getBlowPowerRatio(actor), false);
    }

    if (damage_mgr) {
        record->_10 = damage_mgr->getField50();
        record->_14 = damage_mgr->getField54();
        switch (record->_14) {
        case 17:
        case 21:
        case 22:
            record->_14 = 15;
            break;
        default:
            break;
        }
        record->flags = damage_mgr->getDamageFlags();

        if (damage_mgr->getPosition(&record->pos))
            record->pos -= damage_mgr->mActor->getMtx().getTranslation();
        else
            record->pos = sead::Vector3f::zero;
        if (!damage_mgr->getDamageDir(&record->damage_dir))
            record->damage_dir = sead::Vector3f::ez;
        if (!damage_mgr->getHitDirection(&record->hit_dir))
            record->hit_dir = sead::Vector3f::ez;
        if (!damage_mgr->getDamageImpulse(&record->impulse))
            record->impulse = sead::Vector3f::zero;
    }

    if (mIsBlowVelocityChanged) {
        mIsBlowVelocityChanged = false;
        StasisMgr::instance()->emitLockedVectorEffectForRecord(actor, this);
    }
    return true;
}

// NON_MATCHING: the checks of the bools are compiled differently
void StasisDamageRecords::updateFlashColor(gsys::Model* model, bool start) {
    const f32 max = StasisMgr::getFlashColorMaxMaybe();
    f32 value;
    if (start) {
        const f32 num = StasisMgr::getFlashNumMaybe() - 1;
        mFlashTimer = max + StasisMgr::getFlashRate() * num;
        value = sead::Mathf::clampMax(mFlashTimer, max);
    } else {
        if (mFlashTimer < 0.0f)
            return;

        if (sead::Mathf::chase(&mFlashTimer, 0.0f,
                               StasisMgr::getFlashRate() *
                                   ksys::VFR::instance()->getDeltaFrame())) {
            value = 0.0f;
            mFlashTimer = -1.0f;
        } else {
            value = mFlashTimer;
            if (value >= max)
                return;
        }
    }

    const sead::Color4f color(value, value, value, 0.0f);
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(model, color);
}

bool StasisDamageRecords::pop(DamageMgr* damage_mgr) {
    if (mRecords.empty())
        return true;

    if (mPopTimer != 0) {
        --mPopTimer;
        return false;
    }

    if (mHasBlowVelocity)
        applyImpulse(damage_mgr);

    const auto& record = mRecords.front();
    damage_mgr->mField_40 = record._c;
    const s32 damage = record.damage;
    damage_mgr->mDamage = damage_mgr->mActor->receivesStasisDamage() ? damage : 0;
    damage_mgr->mField_48 = record._8;
    damage_mgr->mMinDmg = record.min_damage;
    damage_mgr->mField_50 = record._10;
    damage_mgr->mField_54 = record._14;
    damage_mgr->mDamageFlags = record.flags;
    damage_mgr->_216.set(2);
    damage_mgr->mDamageType = 9;
    damage_mgr->mStasisDamagePos = damage_mgr->mActor->getMtx().getTranslation() + record.pos;
    damage_mgr->mStasisHitDir = record.hit_dir;
    damage_mgr->mStasisDamageImpulse = record.impulse;
    damage_mgr->mStasisDamageDir = record.damage_dir;
    mRecords.popFront();

    if (mRecords.empty()) {
        damage_mgr->mField_54 = 0x16;
        return true;
    }

    mPopTimer = 3;
    return false;
}

void StasisDamageRecords::applyImpulse(DamageMgr* damage_mgr) {
    auto* actor = damage_mgr->mActor;
    if (!actor)
        return;

    if (auto* body = actor->getMainBody())
        body->getCenterOfMassInWorld(&mBlowPos);

    sead::Vector3f impulse = mBlowVelocity;
    const f32 mass = actor->getMass();
    if (mHasBlowVelocity) {
        const f32 ratio = getBlowVelocityRatio(mass);
        if (ratio > 1.0f)
            impulse *= 1.0f / ratio;
    }

    actor->setBodyVelocityMaybe(sead::Vector3f::zero, sead::Vector3f::zero);
    actor->applyImpulse(impulse, mBlowPos, true, false, false);

    if (mRecords.empty())
        return;

    // Everything is applied at once.
    auto& last = mRecords.back();
    for (auto* it = &mRecords.front(); it != &last; it = &mRecords.front()) {
        const Record record = *it;
        last.damage += record.damage;
        last.min_damage += record.min_damage;
        last._8 = sead::Mathi::max(last._8, record._8);
        last._c = sead::Mathi::max(last._c, record._c);
        mRecords.popFront();
    }

    actor->set686(StasisMgr::instance()->emitLockedTraceEffect(actor->getMtx()));
}

void StasisDamageRecords::accumulateBlowVelocity(ksys::act::Actor* actor,
                                                 const sead::Vector3f& velocity,
                                                 const sead::Vector3f& pos, bool is_attack, bool a5,
                                                 bool a6, s32 attack_type) {
    mBlowPos = pos;

    f32 num_attacks = 1.0f;
    if (is_attack) {
        const s32 num = sead::Mathi::clampMax(mNumAttacks + 1, mRecords.capacity());
        mNumAttacks = num;
        num_attacks = num;
    }

    f32 speed = num_attacks * velocity.length();

    auto* player_info = PlayerInfo::instance();
    ksys::act::ActorLinkConstDataAccess player;
    if (player_info) {
        ksys::act::acquireActor(&player_info->getPlayerLink(), &player);
        if (attack_type != -1) {
            s32 max_count;
            switch (attack_type) {
            case 0:
                max_count = PlayerBase::getStopTimerImpulseMaxCountSmallSword(player);
                break;
            case 1:
                max_count = PlayerBase::getStopTimerImpulseMaxCountLargeSword(player);
                break;
            default:
                max_count = PlayerBase::getStopTimerImpulseMaxCountSpear(player);
                break;
            }
            if (actor->getMass() > 0.0f) {
                max_count = sead::Mathi::max(max_count, 1);
                const f32 limit = PlayerBase::getStopTimerBlowSpeedLimit(player) * 30.0f;
                speed = limit / max_count * actor->getMass();
            }
        }
    }

    if (!(speed > 0.0f))
        return;

    if (mHasBlowVelocity)
        speed += mBlowVelocity.length();
    else
        mHasBlowVelocity = true;

    if (player_info && is_attack && a5) {
        sead::Vector3f dir = {velocity.x, 0, velocity.z};
        const f32 length = dir.length();
        if (length > 0.0f)
            dir *= speed / length;
        else
            dir.z = speed;
        const f32 angle = sead::Mathf::deg2rad(PlayerBase::getStopTimerBlowAngle(player));
        const f32 cos = std::cos(angle);
        const f32 sin = std::sin(angle);
        mBlowVelocity.set(dir.x * cos, speed * sin, dir.z * cos);
    } else {
        mBlowVelocity = velocity;
        const f32 length = mBlowVelocity.length();
        if (length > 0.0f)
            mBlowVelocity *= speed / length;
    }
    mIsBlowVelocityChanged = true;

    if (!a6)
        push(nullptr, actor);
}

void StasisDamageRecords::resetFlashColor(gsys::Model* model) {
    if (mFlashTimer > 0.0f) {
        mFlashTimer = -1.0f;
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(model, sNoDamageColor);
    }
}

}  // namespace uking::act
