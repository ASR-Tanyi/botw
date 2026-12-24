#include "Game/Actor/Behavior/behaviorAddRigidBodyToWorld.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"

namespace uking::behavior {

AddRigidBodyToWorld::AddRigidBodyToWorld(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AddRigidBodyToWorld::~AddRigidBodyToWorld() = default;

bool AddRigidBodyToWorld::init_(sead::Heap* heap) {
    return true;
}

void AddRigidBodyToWorld::enter() {
    mIsAddedToWorld = false;

    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    auto* bodies = physics->findRigidBodySet(mRigidBodySetName_s);
    if (!bodies) {
        // The name was probably used for an error message.
        mActor->getParam()->getRes().mActorLink->getUsers().getAIProgram();
        return;
    }

    bodies->addToWorld();
    if (*mEnableNavMeshCut_s)
        physics->addNavMeshCutsMaybe(nullptr);
    mIsAddedToWorld = true;
}

void AddRigidBodyToWorld::calc() {}

void AddRigidBodyToWorld::leave() {
    if (!mIsAddedToWorld)
        return;

    if (auto* physics = mActor->getPhysics()) {
        if (auto* bodies = physics->findRigidBodySet(mRigidBodySetName_s)) {
            bodies->removeFromWorld();
            if (*mEnableNavMeshCut_s)
                physics->removeNavMeshCutsMaybe();
        }
    }
    mIsAddedToWorld = false;
}

void AddRigidBodyToWorld::loadParams() {
    getStaticParam(&mEnableNavMeshCut_s, "EnableNavMeshCut");
    getStaticParam(&mRigidBodySetName_s, "RigidBodySetName");
}

}  // namespace uking::behavior
