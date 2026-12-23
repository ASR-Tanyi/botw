#include "Game/Actor/Behavior/behaviorSetRagdollBodyForceKeyframed.h"

namespace uking::behavior {

SetRagdollBodyForceKeyframed::SetRagdollBodyForceKeyframed(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetRagdollBodyForceKeyframed::~SetRagdollBodyForceKeyframed() = default;

bool SetRagdollBodyForceKeyframed::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetRagdollBodyForceKeyframed::enter() {}

void SetRagdollBodyForceKeyframed::calc() {}

// FIXME: implement
void SetRagdollBodyForceKeyframed::leave() {}

void SetRagdollBodyForceKeyframed::loadParams() {
    for (u32 i = 0; i < 2; ++i) {
        sead::FixedSafeString<32> name;
        name.format("RagdollBodyName%d", i);
        getStaticParam(&mRagdollBodyNames_s[i], name);
    }
}

}  // namespace uking::behavior
