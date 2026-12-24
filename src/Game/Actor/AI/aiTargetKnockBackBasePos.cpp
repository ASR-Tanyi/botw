#include "Game/Actor/AI/aiTargetKnockBackBasePos.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetKnockBackBasePos::TargetKnockBackBasePos(const InitArg& arg) : TargetActorPos(arg) {}

TargetKnockBackBasePos::~TargetKnockBackBasePos() = default;

bool TargetKnockBackBasePos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetKnockBackBasePos::enter_(ksys::act::ai::InlineParamPack* params) {
    getDamageImpactDir(&mBasePos, mActor, act::getDamageManager(mActor));
    mBasePos *= -3.0f;
    mBasePos += mActor->getMtx().getTranslation();
    TargetActorPos::enter_(params);
}

void TargetKnockBackBasePos::calc_() {
    TargetActorPos::calc_();
}

void TargetKnockBackBasePos::leave_() {
    TargetActorPos::leave_();
}

void TargetKnockBackBasePos::getTargetPos(sead::Vector3f* pos) {
    *pos = mBasePos;
}

void TargetKnockBackBasePos::loadParams_() {
    TargetActorPos::loadParams_();
}

}  // namespace uking::ai
