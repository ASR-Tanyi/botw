#include "Game/Actor/Behavior/behaviorEmitCreateDeleteEffect.h"

namespace uking::behavior {

EmitCreateDeleteEffect::EmitCreateDeleteEffect(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

EmitCreateDeleteEffect::~EmitCreateDeleteEffect() = default;

bool EmitCreateDeleteEffect::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void EmitCreateDeleteEffect::enter() {}

// FIXME: implement
void EmitCreateDeleteEffect::calc() {}

void EmitCreateDeleteEffect::leave() {}

void EmitCreateDeleteEffect::loadParams() {
    getStaticParam(&mEffectName_s, "EffectName");
}

}  // namespace uking::behavior
