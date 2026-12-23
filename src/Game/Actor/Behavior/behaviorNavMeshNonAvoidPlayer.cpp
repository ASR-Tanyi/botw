#include "Game/Actor/Behavior/behaviorNavMeshNonAvoidPlayer.h"

namespace uking::behavior {

NavMeshNonAvoidPlayer::NavMeshNonAvoidPlayer(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

NavMeshNonAvoidPlayer::~NavMeshNonAvoidPlayer() = default;

bool NavMeshNonAvoidPlayer::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void NavMeshNonAvoidPlayer::enter() {}

void NavMeshNonAvoidPlayer::calc() {}

// FIXME: implement
void NavMeshNonAvoidPlayer::leave() {}

void NavMeshNonAvoidPlayer::loadParams() {}

}  // namespace uking::behavior
