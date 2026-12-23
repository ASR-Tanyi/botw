#include "Game/Actor/Behavior/behaviorGiantDownReaction.h"

namespace uking::behavior {

GiantDownReaction::GiantDownReaction(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

GiantDownReaction::~GiantDownReaction() = default;

bool GiantDownReaction::init_(sead::Heap* heap) {
    return true;
}

void GiantDownReaction::enter() {
    _70 = false;
    _74 = -1.0f;
}

// FIXME: implement
void GiantDownReaction::calc() {}

void GiantDownReaction::leave() {}

void GiantDownReaction::loadParams() {
    getStaticParam(&mIntervalTime_s, "IntervalTime");
    getStaticParam(&mDownCheckRagdollRbName_s, "DownCheckRagdollRbName");
    for (u32 i = 0; i < 3; ++i) {
        sead::FixedSafeString<32> name;
        name.format("GroundCheckRagdollRbName%d", i);
        getStaticParam(&mGroundCheckRagdollRbNames_s[i], name);
    }
}

}  // namespace uking::behavior
