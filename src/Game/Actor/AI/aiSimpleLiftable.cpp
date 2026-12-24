#include "Game/Actor/AI/aiSimpleLiftable.h"

namespace uking::ai {

SimpleLiftable::SimpleLiftable(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void SimpleLiftable::enter_(ksys::act::ai::InlineParamPack* params) {
    resetLiftState();
    changeToInitialChild();
}

void SimpleLiftable::changeToNormalChild() {
    changeChild("通常");
}

bool SimpleLiftable::isNormalState() {
    return isCurrentChild("通常");
}

}  // namespace uking::ai
