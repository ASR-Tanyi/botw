#include "Game/Actor/Behavior/behaviorEmitHalfLifeDamageSe.h"

namespace uking::behavior {

EmitHalfLifeDamageSe::EmitHalfLifeDamageSe(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

EmitHalfLifeDamageSe::~EmitHalfLifeDamageSe() = default;

bool EmitHalfLifeDamageSe::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void EmitHalfLifeDamageSe::enter() {}

// FIXME: implement
void EmitHalfLifeDamageSe::calc() {}

void EmitHalfLifeDamageSe::leave() {}

void EmitHalfLifeDamageSe::loadParams() {}

}  // namespace uking::behavior
