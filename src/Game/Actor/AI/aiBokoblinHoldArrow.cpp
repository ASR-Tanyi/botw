#include "Game/Actor/AI/aiBokoblinHoldArrow.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

BokoblinHoldArrow::BokoblinHoldArrow(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void BokoblinHoldArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(pos, "TargetPos", -1);
    changeChild("溜め", &child_params);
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
