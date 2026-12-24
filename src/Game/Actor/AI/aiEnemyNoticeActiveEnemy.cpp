#include "Game/Actor/AI/aiEnemyNoticeActiveEnemy.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNoticeActiveEnemy::EnemyNoticeActiveEnemy(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNoticeActiveEnemy::~EnemyNoticeActiveEnemy() = default;

bool EnemyNoticeActiveEnemy::init_(sead::Heap* heap) {
    _4c = 15;
    _50 = 30;
    return true;
}

void EnemyNoticeActiveEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    _48 = _4c == _50 ? _4c : sead::GlobalRandom::instance()->getS32Range(_4c, _50);
    changeToNoticeChild();
}

void EnemyNoticeActiveEnemy::changeToNoticeChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addActor(*mTargetActor_d, "TargetActor", -1);
    changeChild("気づき", &params);
}

void EnemyNoticeActiveEnemy::changeToActChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addActor(*mTargetActor_d, "TargetActor", -1);
    changeChild("行動", &params);
}

void EnemyNoticeActiveEnemy::leave_() {
    clearBoneControlLookAt(mActor);
}

void EnemyNoticeActiveEnemy::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void EnemyNoticeActiveEnemy::updateLookAt() {
    if (isCurrentChild("気づき")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        const auto& actor_mtx = accessor.getActorMtx();
        sead::Vector3f pos;
        actor_mtx.getTranslation(pos);
        setBoneControlLookAtPosWithOffset(mActor, pos);
    } else {
        clearBoneControlLookAt(mActor);
    }
}

}  // namespace uking::ai
