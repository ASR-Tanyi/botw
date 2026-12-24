#include "Game/Actor/AI/aiEnemyNoticeSound.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNoticeSound::EnemyNoticeSound(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyNoticeSound::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_1000000);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);
    mTimer.value = 30.0f;
    changeToNotice();
}

void EnemyNoticeSound::changeToNotice() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("気づき", &params);
}

void EnemyNoticeSound::changeToNoticeChildMaybe() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("気づき", &params);
}

void EnemyNoticeSound::leave_() {
    clearBoneControlLookAt(mActor);
}

void EnemyNoticeSound::calc_() {
    if (!isCurrentChild("気づき")) {
        mTimer.update();
        if (mTimer.value < 0) {
            mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);
            mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
        }
    }
    updateLookAt();
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("気づき")) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("行動", &params);
        } else if (getCurrentChild()->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    }
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void EnemyNoticeSound::changeToActionChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("行動", &params);
}

void EnemyNoticeSound::updateLookAt() {
    if (isCurrentChild("気づき")) {
        sead::Vector3f target_pos;
        target_pos.set(*mTargetPos_d);
        setBoneControlLookAtPosWithOffset(mActor, target_pos);
    } else {
        clearBoneControlLookAt(mActor);
    }
}

void EnemyNoticeSound::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
