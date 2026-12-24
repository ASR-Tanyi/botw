#include "Game/Actor/AI/aiRodEnemyFindPlayer.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

RodEnemyFindPlayer::RodEnemyFindPlayer(const InitArg& arg) : LandHumEnemyFindPlayer(arg) {}

RodEnemyFindPlayer::~RodEnemyFindPlayer() = default;

bool RodEnemyFindPlayer::init_(sead::Heap* heap) {
    return LandHumEnemyFindPlayer::init_(heap);
}

void RodEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    LandHumEnemyFindPlayer::enter_(params);
    mMagicCheckTimer = *mMagicCheckInterval_s;
}

void RodEnemyFindPlayer::leave_() {
    LandHumEnemyFindPlayer::leave_();
}

void RodEnemyFindPlayer::calc_() {
    ksys::Timer::update(&mMagicCheckTimer, -1.0f);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ロッド攻撃")) {
            if (auto* enemy = static_cast<act::Enemy*>(mActor))
                enemy->resetAttackTimer(*mMagicCheckInterval_s);
            if (canAttackTarget())
                changeToBattle();
            else
                changeToNotice();
            return;
        }
    } else if (child->isChangeable() && mMagicCheckTimer <= 0) {
        mMagicCheckTimer = *mMagicCheckInterval_s;
        if (canStartMagicAttack()) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("ロッド攻撃", &params);
            return;
        }
    }

    if (isCurrentChild("ロッド攻撃"))
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
    LandHumEnemyFindPlayer::calc_();
}

bool RodEnemyFindPlayer::canStartMagicAttack() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->getAttackTimer().value <= sead::Mathf::epsilon()))
        return false;
    if (sead::GlobalRandom::instance()->getF32() * 100.0f < *mMagicPer_s)
        return false;

    sead::Vector3f pos;
    enemy->getMtx().getTranslation(pos);
    sead::Vector3f dir = -(pos - getEnemyTargetPos(mActor));
    if (dir.normalize() > act::getWeaponAttackRange(enemy, *mRodWeaponIdx_s))
        return false;

    sead::Vector3f front;
    enemy->getMtx().getBase(front, 2);
    if (!(dir.dot(front) >= std::cos(*mMagicAttackDir_s)))
        return false;

    if (!isCurrentChild("戦闘") && !isCurrentChild("威嚇") && !isCurrentChild("ナビメッシュ無し") &&
        !isCurrentChild("気づき")) {
        return false;
    }
    return !act::rayCastGround(enemy->getMtx().getTranslation(), getEnemyTargetPos(enemy), 0.8f,
                               nullptr, nullptr, nullptr);
}

void RodEnemyFindPlayer::loadParams_() {
    LandHumEnemyFindPlayer::loadParams_();
    getStaticParam(&mMagicPer_s, "MagicPer");
    getStaticParam(&mMagicIntervalIntensity_s, "MagicIntervalIntensity");
    getStaticParam(&mMagicCheckInterval_s, "MagicCheckInterval");
    getStaticParam(&mRodWeaponIdx_s, "RodWeaponIdx");
    getStaticParam(&mMagicAttackDir_s, "MagicAttackDir");
}

}  // namespace uking::ai
