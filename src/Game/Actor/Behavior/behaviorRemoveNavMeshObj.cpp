#include "Game/Actor/Behavior/behaviorRemoveNavMeshObj.h"

namespace uking::behavior {

RemoveNavMeshObj::RemoveNavMeshObj(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

RemoveNavMeshObj::~RemoveNavMeshObj() = default;

bool RemoveNavMeshObj::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void RemoveNavMeshObj::enter() {}

void RemoveNavMeshObj::calc() {}

// FIXME: implement
void RemoveNavMeshObj::leave() {}

void RemoveNavMeshObj::loadParams() {}

}  // namespace uking::behavior
