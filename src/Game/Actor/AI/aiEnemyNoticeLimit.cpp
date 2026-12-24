#include "Game/Actor/AI/aiEnemyNoticeLimit.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNoticeLimit::EnemyNoticeLimit(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyNoticeLimit::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyNoticeLimit::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasEnemyTarget(mActor)) {
        act::EnemyNoticeLimitMgr::Entry entry;
        entry.link.acquire(mActor, false);
        entry.distance = (mActor->getMtx().getTranslation() - getEnemyTargetPos(mActor)).length();
        if (act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().tryAdd(entry, *mOverNum_s))
            changeToWithinLimitChild();
        else
            changeToOverLimitChild();
    } else {
        changeToOverLimitChild();
        setFailed();
    }
}

void EnemyNoticeLimit::leave_() {
    act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().remove(mActor);
}

void EnemyNoticeLimit::changeToWithinLimitChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("定員内", &params);
}

void EnemyNoticeLimit::changeToOverLimitChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("定員オーバー", &params);
}

void EnemyNoticeLimit::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed() && child->isChangeable()) {
        if (isCurrentChild("定員オーバー")) {
            if (hasEnemyTarget(mActor)) {
                act::EnemyNoticeLimitMgr::Entry entry;
                entry.link.acquire(mActor, false);
                entry.distance =
                    (mActor->getMtx().getTranslation() - getEnemyTargetPos(mActor)).length();
                if (act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().tryAdd(entry,
                                                                                    *mOverNum_s)) {
                    changeToWithinLimitChild();
                }
            } else {
                setFailed();
            }
        } else if (!act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().contains(mActor)) {
            changeToOverLimitChild();
        }
    }
    child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
}

void EnemyNoticeLimit::loadParams_() {
    getStaticParam(&mOverNum_s, "OverNum");
}

}  // namespace uking::ai
