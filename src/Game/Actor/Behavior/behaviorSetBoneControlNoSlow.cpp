#include "Game/Actor/Behavior/behaviorSetBoneControlNoSlow.h"

namespace uking::behavior {

SetBoneControlNoSlow::SetBoneControlNoSlow(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetBoneControlNoSlow::~SetBoneControlNoSlow() = default;

bool SetBoneControlNoSlow::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetBoneControlNoSlow::enter() {}

void SetBoneControlNoSlow::calc() {}

// FIXME: implement
void SetBoneControlNoSlow::leave() {}

void SetBoneControlNoSlow::loadParams() {}

}  // namespace uking::behavior
