#include "Game/Actor/AI/aiLinkageEnemyNormal.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LinkageEnemyNormal::LinkageEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

LinkageEnemyNormal::~LinkageEnemyNormal() = default;

bool LinkageEnemyNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void LinkageEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void LinkageEnemyNormal::leave_() {
    EnemyNormal::leave_();
}

void LinkageEnemyNormal::calc_() {
    getCurrentChild();
    if (!isCurrentChild("連携") && mTargetNoticeReceiver.isReceived()) {
        changeToLinkage(mTargetNoticeReceiver.mPayload.getData());
        mTargetNoticeReceiver.reset();
        return;
    }
    EnemyNormal::calc_();
}

void LinkageEnemyNormal::changeToLinkage(const ksys::act::BaseProcLink& target) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    if (auto* awareness = mActor->getAwareness())
        awareness->setAllSensorScales(1);

    ksys::act::ai::InlineParamPack params;
    params.addActor(target, "TargetActor", -1);
    changeChild("連携", &params);
}

bool LinkageEnemyNormal::handleMessage_(const ksys::Message* message) {
    if (isChangeable() && mTargetNoticeReceiver.receive(*message))
        return true;
    return EnemyNormal::handleMessage_(message);
}

void LinkageEnemyNormal::getNoticeResponse(NoticeResponse* response, s32 idx) {
    if (isCurrentChild("連携"))
        response->type = NoticeType::None;
    else
        EnemyNormal::getNoticeResponse(response, idx);
}

void LinkageEnemyNormal::getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) {
    if (!isCurrentChild("連携")) {
        EnemyNormal::getNoticeResponseOnChildEnd(response, idx);
        return;
    }

    const auto type = getNoticeType(idx);
    switch (type) {
    case NoticeType::Player:
    case NoticeType::OtherTarget:
    case NoticeType::SuspiciousPerson:
        response->flags.set(6);
        response->type = type;
        response->range = RangeType::Short;
        break;
    default:
        response->type = NoticeType::None;
        break;
    }
}

void LinkageEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
}

}  // namespace uking::ai
