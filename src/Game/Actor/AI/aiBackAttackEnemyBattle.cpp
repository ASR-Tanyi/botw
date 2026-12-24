#include "Game/Actor/AI/aiBackAttackEnemyBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actGravityUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

BackAttackEnemyBattle::BackAttackEnemyBattle(const InitArg& arg) : EnemyBattle(arg) {}

bool BackAttackEnemyBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void BackAttackEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!sead::DynamicCast<act::Enemy>(mActor)) {
        setFailed();
        return;
    }

    if (isBackAttackAllowed()) {
        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2(0x2000000));
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2(0x1000000));
        changeToBackAttack();
    } else {
        EnemyBattle::enter_(params);
    }
}

void BackAttackEnemyBattle::leave_() {
    EnemyBattle::leave_();
}

bool BackAttackEnemyBattle::isBackAttackAllowed() {
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1))
        return false;
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0))
        return false;
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4))
        return false;
    if (!isBehindTarget())
        return false;

    auto* actor = mActor;
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    const sead::Vector3f target_pos = getEnemyTargetPos(actor);
    sead::Vector3f target_dir = target_pos - pos;
    target_dir.y = 0;
    target_dir.normalize();

    sead::Vector3f velocity = getEnemyTargetVelocity(actor);
    velocity.y = 0;
    if (velocity.normalize() < 0.1f)
        return false;
    return target_dir.dot(velocity) >= std::cos(sead::Mathf::deg2rad(30));
}

void BackAttackEnemyBattle::changeToBackAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("背面攻撃", &params);
    addDamageCallback(mActor, 4, &_98);
}

void BackAttackEnemyBattle::calc_() {
    if (!isCurrentChild("背面攻撃")) {
        EnemyBattle::calc_();
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        removeDamageCallback(mActor, &_98);
        if (child->isFailed()) {
            setFailed();
        } else {
            resetAttackIntervalTimer();
            changeToBattlePrepare();
        }
    } else {
        getCurrentChild()->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
    }
}

bool BackAttackEnemyBattle::isBehindTarget() {
    sead::Vector3f up;
    act::getActorUpDir(&up, mActor);

    const auto& target_mtx = getEnemyTargetMtx(mActor);
    sead::Vector3f target_front;
    target_mtx.getBase(target_front, 2);
    ksys::util::projectOnPlane(&target_front, target_front, up);
    target_front.normalize();

    const auto& mtx = mActor->getMtx();
    sead::Vector3f target_dir;
    target_mtx.getTranslation(target_dir);
    target_dir -= mtx.getTranslation();
    ksys::util::projectOnPlane(&target_dir, target_dir, up);
    target_dir.normalize();
    return target_front.dot(target_dir) >= std::cos(*mBackAttackAngle_s);
}

void BackAttackEnemyBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mBackAttackAngle_s, "BackAttackAngle");
}

}  // namespace uking::ai
