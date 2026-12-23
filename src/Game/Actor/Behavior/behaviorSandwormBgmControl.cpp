#include "Game/Actor/Behavior/behaviorSandwormBgmControl.h"

namespace uking::behavior {

SandwormBgmControl::SandwormBgmControl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SandwormBgmControl::~SandwormBgmControl() = default;

bool SandwormBgmControl::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SandwormBgmControl::enter() {}

void SandwormBgmControl::loadParams() {
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mIsEnable_s, "IsEnable");
}

}  // namespace uking::behavior
