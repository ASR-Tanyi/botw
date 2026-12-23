#include "Game/Actor/Player/AI/aiPlayerCaught.h"

namespace uking::ai {

PlayerCaught::PlayerCaught(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool PlayerCaught::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerCaught::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void PlayerCaught::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool PlayerCaught::isFinished() const {
    const auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return false;
    return true;
}

}  // namespace uking::ai
