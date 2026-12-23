#include "Game/Actor/Behavior/behaviorSetThroughArrow.h"

namespace uking::behavior {

SetThroughArrow::SetThroughArrow(const InitArg& arg) : SetDamageCallback(arg) {}

SetThroughArrow::~SetThroughArrow() = default;

bool SetThroughArrow::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

// FIXME: implement
void SetThroughArrow::enter() {}

void SetThroughArrow::calc() {
    SetDamageCallback::calc();
}

// FIXME: implement
void SetThroughArrow::leave() {}

void SetThroughArrow::loadParams() {
    SetDamageCallback::loadParams();
}

bool SetThroughArrow::HitFilter::shouldIgnoreHit(void* a1, void* a2, void* a3, void* a4, void* a5,
                                                 void* a6, const HitInfoMaybe& info) {
    return (info.type_flags & 8) != 0;
}

}  // namespace uking::behavior
