#include "Game/Actor/Behavior/behaviorForceSealSilentKill.h"

namespace uking::behavior {

ForceSealSilentKill::ForceSealSilentKill(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

ForceSealSilentKill::~ForceSealSilentKill() = default;

bool ForceSealSilentKill::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ForceSealSilentKill::enter() {}

void ForceSealSilentKill::calc() {}

// FIXME: implement
void ForceSealSilentKill::leave() {}

void ForceSealSilentKill::loadParams() {
    getAITreeVariable(&mForceSealSilentKillCount_a, "ForceSealSilentKillCount");
}

}  // namespace uking::behavior
