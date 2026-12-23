#include "Game/Actor/Behavior/behaviorHitIceBlockBreak.h"

namespace uking::behavior {

HitIceBlockBreak::HitIceBlockBreak(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

HitIceBlockBreak::~HitIceBlockBreak() = default;

// FIXME: implement
bool HitIceBlockBreak::init_(sead::Heap* heap) {
    return true;
}

void HitIceBlockBreak::enter() {}

// FIXME: implement
void HitIceBlockBreak::calc() {}

// FIXME: implement
void HitIceBlockBreak::sendBreakMsgToHitIceBlocks() {}

void HitIceBlockBreak::leave() {}

void HitIceBlockBreak::loadParams() {
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
}

}  // namespace uking::behavior
