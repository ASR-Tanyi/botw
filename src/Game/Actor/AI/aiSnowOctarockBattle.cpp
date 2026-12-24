#include "Game/Actor/AI/aiSnowOctarockBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actPartsActorList.h"

namespace uking::ai {

SnowOctarockBattle::SnowOctarockBattle(const InitArg& arg) : EnemyBattle(arg) {}

SnowOctarockBattle::~SnowOctarockBattle() = default;

bool SnowOctarockBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void SnowOctarockBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mAttackCount = 0;
    EnemyBattle::enter_(params);
}

void SnowOctarockBattle::leave_() {
    EnemyBattle::leave_();
}

void SnowOctarockBattle::calc_() {
    if (isFinished() || isFailed())
        return;

    if (isCurrentChild("戦闘攻撃")) {
        auto* child = getCurrentChild();
        if ((child->isFinished() || child->isFailed()) && !(mAttackCount < 5)) {
            setFailed();
            return;
        }
    }

    EnemyBattle::calc_();
    if (mAttackCount > 0 && act::isEnemyFightingMaybe(mActor, true))
        mAttackCount = 0;
    getCurrentChild()->setDynamicParam(getEnemyTargetVelocity(mActor), "TargetVel");
}

bool SnowOctarockBattle::isReadyToAttack() {
    auto* parts = mActor->getPartsActorList();
    if (!parts || (!parts->getPartLink(mShootActorKey_s).hasProc() &&
                   !parts->getPartLink(mVacuumPartsKey_s).hasProc())) {
        return false;
    }

    const auto* unk = mActor->get598();
    if (unk) {
        const s32 state = unk->_1c;
        if (state == 0 || state == 1)
            return true;
    }

    sead::Vector3f target_front;
    calcEnemyTargetFacingDirXZMaybe(&target_front, mActor);
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f dir = pos - getEnemyTargetPos(mActor);
    dir.y = 0;
    dir.normalize();
    return dir.dot(target_front) >= std::cos(sead::Mathf::deg2rad(45));
}

void SnowOctarockBattle::setAttackParams(ksys::act::ai::InlineParamPack* params) {
    params->addVec3(getEnemyTargetVelocity(mActor), "TargetVel", -1);
}

void SnowOctarockBattle::changeToBattleAttack() {
    if (!act::isEnemyFightingMaybe(mActor, true))
        ++mAttackCount;
    EnemyBattle::changeToBattleAttack();
}

void SnowOctarockBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mVacuumPartsKey_s, "VacuumPartsKey");
    getStaticParam(&mShootActorKey_s, "ShootActorKey");
}

}  // namespace uking::ai
