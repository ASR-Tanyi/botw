#include "Game/Actor/AI/aiAssassinBossFirstBattle.h"
#include <prim/seadStringBuilder.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"

namespace uking::ai {

AssassinBossFirstBattle::AssassinBossFirstBattle(const InitArg& arg) : EnemyBattle(arg) {}

AssassinBossFirstBattle::~AssassinBossFirstBattle() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        sead::FixedSafeString<32> key;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            key.format("%s%d", mIronBallKeyName_s.cstr(), i);
            enemy->removePart(key);
        }
    }
    mIronBallMessageSenders.freeBuffer();
}

bool AssassinBossFirstBattle::init_(sead::Heap* heap) {
    if (*mIronBallNum_s > 0)
        mIronBallMessageSenders.tryAllocBuffer(*mIronBallNum_s, heap);
    if (!mIronBallMessageSenders.isBufferReady())
        return false;

    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        sead::FixedSafeString<32> key;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            key.format("%s%d", mIronBallKeyName_s.cstr(), i);
            enemy->addPart(key, heap);
        }
    }

    for (s32 i = 0; i < *mIronBallNum_s; ++i)
        mIronBallMessageSenders[i].setActor(mActor);
    return true;
}

void AssassinBossFirstBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    _d0 = 15;
    _cc = 10;
}

void AssassinBossFirstBattle::leave_() {
    EnemyBattle::leave_();
    notifyIronBalls(6, 0);
}

// NON_MATCHING: the squares are calculated in a different order (in all functions that use this)
inline f32 AssassinBossFirstBattle::getHorizontalDistanceToTarget() const {
    auto* actor = mActor;
    sead::Vector3f diff = getEnemyTargetPos(actor) - actor->getMtx().getTranslation();
    diff.y = 0;
    return diff.length();
}

void AssassinBossFirstBattle::calc_() {
    if (getCurrentChild()->isChangeable() && isCurrentChild("戦闘攻撃") &&
        getHorizontalDistanceToTarget() <= *mAttackInterseptDist_s) {
        notifyIronBalls(5, 45);
        changeToBattlePrepare();
    } else {
        EnemyBattle::calc_();
    }
}

// NON_MATCHING: regalloc
void AssassinBossFirstBattle::notifyIronBalls(s32 a1, s32 a2) {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return;

    sead::FixedSafeString<32> key;
    for (s32 i = 0; i < *mIronBallNum_s; ++i) {
        key.format("%s%d", mIronBallKeyName_s.cstr(), i);
        auto& link = enemy->getPartLink(key);
        auto* actor = mActor;
        const auto pos = actor->getMtx().getTranslation();
        mIronBallMessageSenders[i].mPayload.setData(actor, enemy->getTargetLink(), pos,
                                                    sead::Vector3f::zero, pos, a2, a1, 0);
        mIronBallMessageSenders[i].sendMessageToProcLink(&link, true);
    }
}

// NON_MATCHING: regalloc and the position of one instruction
bool AssassinBossFirstBattle::isTargetInAttackAngle() {
    if (getHorizontalDistanceToTarget() <= *mAttackInterseptDist_s)
        return false;
    return EnemyBattle::isTargetInAttackAngle();
}

bool AssassinBossFirstBattle::isReadyToAttack() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        sead::FixedSafeString<32> key;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            key.format("%s%d", mIronBallKeyName_s.cstr(), i);
            auto& link = enemy->getPartLink(key);
            if (!link.hasProc() || link.hasProcInCalcState())
                return false;
        }
    }
    return true;
}

void AssassinBossFirstBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mIronBallKeyName_s, "IronBallKeyName");
    getStaticParam(&mGuardAngle_s, "GuardAngle");
    getStaticParam(&mAttackInterseptDist_s, "AttackInterseptDist");
}

}  // namespace uking::ai
