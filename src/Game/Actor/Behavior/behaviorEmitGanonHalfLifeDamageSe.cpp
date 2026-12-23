#include "Game/Actor/Behavior/behaviorEmitGanonHalfLifeDamageSe.h"

namespace uking::behavior {

EmitGanonHalfLifeDamageSe::EmitGanonHalfLifeDamageSe(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

EmitGanonHalfLifeDamageSe::~EmitGanonHalfLifeDamageSe() = default;

bool EmitGanonHalfLifeDamageSe::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void EmitGanonHalfLifeDamageSe::enter() {}

// FIXME: implement
void EmitGanonHalfLifeDamageSe::calc() {}

void EmitGanonHalfLifeDamageSe::leave() {}

void EmitGanonHalfLifeDamageSe::loadParams() {}

}  // namespace uking::behavior
