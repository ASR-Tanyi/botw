#include "Game/Actor/Behavior/behaviorSandwormTeraShapeChanger.h"

namespace uking::behavior {

SandwormTeraShapeChanger::SandwormTeraShapeChanger(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SandwormTeraShapeChanger::~SandwormTeraShapeChanger() = default;

bool SandwormTeraShapeChanger::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SandwormTeraShapeChanger::enter() {}

void SandwormTeraShapeChanger::calc() {}

// FIXME: implement
void SandwormTeraShapeChanger::leave() {}

void SandwormTeraShapeChanger::loadParams() {
    getStaticParam(&mEnterShapeIdx_s, "EnterShapeIdx");
    getStaticParam(&mLeaveShapeIdx_s, "LeaveShapeIdx");
    getStaticParam(&mIsSetCurrentShape_s, "IsSetCurrentShape");
}

}  // namespace uking::behavior
