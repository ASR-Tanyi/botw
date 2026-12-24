#include "Game/Actor/AI/aiTargetHomeRangeSelect.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetHomeRangeSelect::TargetHomeRangeSelect(const InitArg& arg) : NewRangeSelect(arg) {}

TargetHomeRangeSelect::~TargetHomeRangeSelect() = default;

bool TargetHomeRangeSelect::init_(sead::Heap* heap) {
    return NewRangeSelect::init_(heap);
}

void TargetHomeRangeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    NewRangeSelect::enter_(params);
}

void TargetHomeRangeSelect::calc_() {
    NewRangeSelect::calc_();
}

void TargetHomeRangeSelect::leave_() {
    NewRangeSelect::leave_();
}

f32 TargetHomeRangeSelect::getDistance() {
    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);
    const sead::Vector3f diff = home_pos - mActor->getMtx().getTranslation();
    return sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);
}

void TargetHomeRangeSelect::loadParams_() {
    NewRangeSelect::loadParams_();
}

}  // namespace uking::ai
