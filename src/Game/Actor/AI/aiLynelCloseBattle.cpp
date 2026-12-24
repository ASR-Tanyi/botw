#include "Game/Actor/AI/aiLynelCloseBattle.h"
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

LynelCloseBattle::LynelCloseBattle(const InitArg& arg) : EnemyBattle(arg) {}

LynelCloseBattle::~LynelCloseBattle() = default;

bool LynelCloseBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void LynelCloseBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    *mLynelAIFlags_a |= 0x800;
}

void LynelCloseBattle::leave_() {
    EnemyBattle::leave_();
}

void LynelCloseBattle::changeToInitialState(ksys::act::ai::InlineParamPack* params) {
    if (!(*mLynelAIFlags_a & 0x800) ||
        (*mBackAngleAction_s == 2 && isTargetBehind() && !isTargetInLargeDamage())) {
        resetAttackIntervalTimer();
        changeToBattleAttack();
        return;
    }
    EnemyBattle::changeToInitialState(params);
}

static void getUpDir(sead::Vector3f* dir, ksys::act::Actor* actor) {
    act::getActorGravity(dir, actor);
    sead::Vector3f up = -*dir;
    if (up.normalize() < sead::Mathf::epsilon())
        up.set(sead::Vector3f::ey);
    dir->set(up);
}

bool LynelCloseBattle::isTargetBehind() const {
    if (!(*mBackAngle_s > 0))
        return false;

    const auto& target_pos = getEnemyTargetPos(mActor);
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);

    sead::Vector3f up;
    getUpDir(&up, mActor);

    sead::Vector3f target_dir;
    target_dir.set(target_pos);
    target_dir -= pos;
    ksys::util::projectOnPlane(&target_dir, target_dir, up);
    target_dir.normalize();

    sead::Vector3f front;
    mActor->getMtx().getBase(front, 2);
    ksys::util::projectOnPlane(&front, front, up);
    front.normalize();
    const f32 angle = sead::Mathf::pi() - *mBackAngle_s;
    return !(front.dot(target_dir) >= std::cos(angle));
}

void LynelCloseBattle::calc_() {
    EnemyBattle::calc_();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;

    if (*mBackAngleAction_s == 0 || !isCurrentChild("戦闘準備") || !isTargetBehind())
        return;

    switch (*mBackAngleAction_s) {
    case 1:
        setFailed();
        break;
    case 2:
        changeToBattleAttack();
        break;
    }
}

bool LynelCloseBattle::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (isCurrentChild("戦闘攻撃") && getCurrentChild()->isFinished() &&
            (*mBackAngleAction_s != 1 || !isTargetBehind()));
}

bool LynelCloseBattle::isFailed() const {
    if (mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed())
        return true;
    if (*mBackAngleAction_s == 1 && isCurrentChild("戦闘攻撃") && getCurrentChild()->isFinished())
        return isTargetBehind();
    return false;
}

void LynelCloseBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mBackAngleAction_s, "BackAngleAction");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
}

}  // namespace uking::ai
