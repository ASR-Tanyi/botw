#include "Game/Actor/Behavior/behaviorNeckControlBase.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

NeckControlBase::NeckControlBase(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

NeckControlBase::~NeckControlBase() = default;

bool NeckControlBase::init_(sead::Heap* heap) {
    return true;
}

void NeckControlBase::enter() {
    sead::Vector3f pos;
    calcLookAtPos(&pos);
    uking::ai::setBoneControlLookAtPos(mActor, pos);
}

// FIXME: implement
void NeckControlBase::calc() {}

void NeckControlBase::leave() {
    uking::ai::clearBoneControlLookAt(mActor);
}

void NeckControlBase::loadParams() {
    getStaticParam(&mIsUpdatePos_s, "IsUpdatePos");
    getStaticParam(&mOffsetToTargetDirXZ_s, "OffsetToTargetDirXZ");
}

}  // namespace uking::behavior
