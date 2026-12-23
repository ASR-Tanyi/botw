#include "Game/Actor/Behavior/behaviorBreakIceBlockAtAttackHit.h"

namespace uking::behavior {

BreakIceBlockAtAttackHit::BreakIceBlockAtAttackHit(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

BreakIceBlockAtAttackHit::~BreakIceBlockAtAttackHit() = default;

bool BreakIceBlockAtAttackHit::init_(sead::Heap* heap) {
    return true;
}

void BreakIceBlockAtAttackHit::enter() {}

// FIXME: implement
void BreakIceBlockAtAttackHit::calc() {}

void BreakIceBlockAtAttackHit::leave() {}

void BreakIceBlockAtAttackHit::loadParams() {}

}  // namespace uking::behavior
