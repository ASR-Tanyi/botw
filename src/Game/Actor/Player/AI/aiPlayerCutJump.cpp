#include "Game/Actor/Player/AI/aiPlayerCutJump.h"

namespace uking::ai {

PlayerCutJump::PlayerCutJump(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool PlayerCutJump::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerCutJump::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void PlayerCutJump::calc_() {
    handlePendingChildChange();
}

bool PlayerCutJump::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool PlayerCutJump::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool PlayerCutJump::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void PlayerCutJump::loadParams_() {}

}  // namespace uking::ai
