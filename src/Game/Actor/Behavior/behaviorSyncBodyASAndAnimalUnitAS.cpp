#include "Game/Actor/Behavior/behaviorSyncBodyASAndAnimalUnitAS.h"

namespace uking::behavior {

void SyncBodyASAndAnimalUnitAS::Listener::call(ksys::act::Actor* actor) {
    syncASFromGearSlot(actor);
}

// FIXME: implement
void SyncBodyASAndAnimalUnitAS::Listener::syncASFromGearSlot(ksys::act::Actor* actor) {}

SyncBodyASAndAnimalUnitAS::SyncBodyASAndAnimalUnitAS(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SyncBodyASAndAnimalUnitAS::~SyncBodyASAndAnimalUnitAS() = default;

bool SyncBodyASAndAnimalUnitAS::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SyncBodyASAndAnimalUnitAS::enter() {}

void SyncBodyASAndAnimalUnitAS::calc() {}

// FIXME: implement
void SyncBodyASAndAnimalUnitAS::leave() {}

void SyncBodyASAndAnimalUnitAS::loadParams() {
    getStaticParam(&mListener.mSeqBank_s, "SeqBank");
    getStaticParam(&mListener.mTargetBone_s, "TargetBone");
    getStaticParam(&mListener.mPreFix_s, "PreFix");
}

}  // namespace uking::behavior
