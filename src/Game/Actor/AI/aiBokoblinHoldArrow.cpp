#include "Game/Actor/AI/aiBokoblinHoldArrow.h"

namespace uking::ai {

BokoblinHoldArrow::BokoblinHoldArrow(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void BokoblinHoldArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void BokoblinHoldArrow::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool BokoblinHoldArrow::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool BokoblinHoldArrow::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (getCurrentChild()->isFinished() && isCurrentChild("発射"));
}

}  // namespace uking::ai
