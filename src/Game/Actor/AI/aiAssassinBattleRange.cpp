#include "Game/Actor/AI/aiAssassinBattleRange.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

AssassinBattleRange::AssassinBattleRange(const InitArg& arg) : EnemyBattle(arg) {}

AssassinBattleRange::~AssassinBattleRange() = default;

bool AssassinBattleRange::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void AssassinBattleRange::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    mScapeGoatTimer = *mScapeGoatCheckInterval_s;
    mServiceTimer = *mServiceCheckInterval_s;
}

void AssassinBattleRange::leave_() {
    EnemyBattle::leave_();
}

inline void AssassinBattleRange::changeToScapeGoat() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("変わり身", &params);
}

inline void AssassinBattleRange::changeToService() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("サービス", &params);
}

inline bool AssassinBattleRange::isTargetFarEnoughForService() const {
    auto* actor = mActor;
    const sead::Vector3f target_pos = getEnemyTargetPos(actor);
    const auto pos = actor->getMtx().getTranslation();
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    return !(dx * dx + dz * dz < sead::Mathf::square(*mServiceDist_s));
}

void AssassinBattleRange::calc_() {
    auto* child = getCurrentChild();

    if (isCurrentChild("変わり身")) {
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
        if (child->isFinished() || child->isFailed()) {
            mScapeGoatTimer = *mScapeGoatCheckInterval_s;
            resetAttackIntervalTimer();
            changeToBattlePrepare();
        }
        return;
    }

    if (isCurrentChild("サービス")) {
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
        if (child->isFinished() || child->isFailed()) {
            mServiceTimer = *mServiceCheckInterval_s;
            changeToBattlePrepare();
        }
        return;
    }

    if (mScapeGoatTimer > 0)
        ksys::Timer::update(&mScapeGoatTimer, -1.0f);
    if (mServiceTimer > 0)
        ksys::Timer::update(&mServiceTimer, -1.0f);

    if (child->isChangeable() || child->isFinished() || child->isFailed()) {
        if (mScapeGoatTimer <= 0 && tryChangeToScapeGoat()) {
            if (isCurrentChild("戦闘攻撃"))
                resetAttackIntervalTimer();
            changeToScapeGoat();
            return;
        }

        if (mServiceTimer <= 0 && isTargetFarEnoughForService()) {
            if (sead::GlobalRandom::instance()->getF32() * 100.0f < *mServicePer_s) {
                if (isCurrentChild("戦闘攻撃"))
                    resetAttackIntervalTimer();
                changeToService();
                return;
            }
            mServiceTimer = *mServiceCheckInterval_s;
        }
    }
    EnemyBattle::calc_();
}

bool AssassinBattleRange::tryChangeToScapeGoat() {
    if (sead::GlobalRandom::instance()->getF32() * 100.0f < *mScapeGoatPer_s) {
        changeToScapeGoat();
        return true;
    }
    mScapeGoatTimer = *mScapeGoatCheckInterval_s;
    return false;
}

bool AssassinBattleRange::isChangeable() const {
    if (isCurrentChild("戦闘攻撃") || isCurrentChild("変わり身"))
        return false;
    return getCurrentChild()->isChangeable();
}

void AssassinBattleRange::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mScapeGoatCheckInterval_s, "ScapeGoatCheckInterval");
    getStaticParam(&mServiceCheckInterval_s, "ServiceCheckInterval");
    getStaticParam(&mServicePer_s, "ServicePer");
    getStaticParam(&mScapeGoatPer_s, "ScapeGoatPer");
    getStaticParam(&mServiceDist_s, "ServiceDist");
}

}  // namespace uking::ai
