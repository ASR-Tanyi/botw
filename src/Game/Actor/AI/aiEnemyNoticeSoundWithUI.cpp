#include "Game/Actor/AI/aiEnemyNoticeSoundWithUI.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

EnemyNoticeSoundWithUI::EnemyNoticeSoundWithUI(const InitArg& arg) : EnemyNoticeSound(arg) {}

EnemyNoticeSoundWithUI::~EnemyNoticeSoundWithUI() = default;

bool EnemyNoticeSoundWithUI::init_(sead::Heap* heap) {
    return EnemyNoticeSound::init_(heap);
}

void EnemyNoticeSoundWithUI::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeSound::enter_(params);
    mPrevTargetActor = *mTargetActor_d;
    if (!isPreyOrSwarm(mTargetActor_d) && (ksys::act::isPlayerProfile(mTargetActor_d) ||
                                           ksys::act::isNotLivingCreature(mTargetActor_d))) {
        mActor->m93(2, 0);
    }
}

void EnemyNoticeSoundWithUI::leave_() {
    EnemyNoticeSound::leave_();
    mActor->m93(0, 0);
}

void EnemyNoticeSoundWithUI::calc_() {
    EnemyNoticeSound::calc_();
    if (!isCurrentChild("行動"))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    if (mPrevTargetActor == *mTargetActor_d)
        return;

    auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
    if (getCurrentChild()->isChangeable() &&
        (!links || !links->hasLinkWithFlags(*mTargetActor_d, 4, true))) {
        changeToNoticeChildMaybe();
    }
    mPrevTargetActor = *mTargetActor_d;
}

void EnemyNoticeSoundWithUI::loadParams_() {
    EnemyNoticeSound::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
