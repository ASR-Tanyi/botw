#include "Game/Actor/Behavior/behaviorAddRigidBodyToWorld.h"

namespace uking::behavior {

AddRigidBodyToWorld::AddRigidBodyToWorld(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AddRigidBodyToWorld::~AddRigidBodyToWorld() = default;

bool AddRigidBodyToWorld::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AddRigidBodyToWorld::enter() {}

void AddRigidBodyToWorld::calc() {}

// FIXME: implement
void AddRigidBodyToWorld::leave() {}

void AddRigidBodyToWorld::loadParams() {
    getStaticParam(&mEnableNavMeshCut_s, "EnableNavMeshCut");
    getStaticParam(&mRigidBodySetName_s, "RigidBodySetName");
}

}  // namespace uking::behavior
