#include "Game/Actor/Behavior/behaviorSyncASFrameToAnimalUnit.h"

namespace uking::behavior {

SyncASFrameToAnimalUnit::SyncASFrameToAnimalUnit(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SyncASFrameToAnimalUnit::~SyncASFrameToAnimalUnit() = default;

bool SyncASFrameToAnimalUnit::init_(sead::Heap* heap) {
    return true;
}

void SyncASFrameToAnimalUnit::enter() {}

// FIXME: implement
void SyncASFrameToAnimalUnit::calc() {}

void SyncASFrameToAnimalUnit::leave() {}

void SyncASFrameToAnimalUnit::loadParams() {
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

}  // namespace uking::behavior
