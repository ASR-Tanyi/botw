#include "Game/Actor/Behavior/behaviorClearFadeInCreate.h"

namespace uking::behavior {

ClearFadeInCreate::ClearFadeInCreate(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

ClearFadeInCreate::~ClearFadeInCreate() = default;

bool ClearFadeInCreate::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ClearFadeInCreate::enter() {}

void ClearFadeInCreate::leave() {}

}  // namespace uking::behavior
