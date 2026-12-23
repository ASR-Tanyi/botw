#include "Game/Actor/Behavior/behaviorNeckControlBase.h"

namespace uking::behavior {

NeckControlBase::NeckControlBase(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

NeckControlBase::~NeckControlBase() = default;

bool NeckControlBase::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void NeckControlBase::enter() {}

// FIXME: implement
void NeckControlBase::calc() {}

// FIXME: implement
void NeckControlBase::leave() {}

void NeckControlBase::loadParams() {
    getStaticParam(&mIsUpdatePos_s, "IsUpdatePos");
    getStaticParam(&mOffsetToTargetDirXZ_s, "OffsetToTargetDirXZ");
}

}  // namespace uking::behavior
