#include "Game/Actor/Action/actionNavMeshConnectAction.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

NavMeshConnectAction::NavMeshConnectAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NavMeshConnectAction::~NavMeshConnectAction() = default;

bool NavMeshConnectAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NavMeshConnectAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void NavMeshConnectAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void NavMeshConnectAction::loadParams_() {}

void NavMeshConnectAction::calc_() {
    if (!_50)
        return;

    ksys::Timer::update(&mTimer, 1.0f);
    if (mTimer < 30.0f)
        return;

    auto* body_set = mActor->getPhysics()->findRigidBodySet("NavMeshConnect");
    if (!body_set)
        return;

    if (mActor->checkBasicSig()) {
        if (mIsAddedToWorld) {
            body_set->removeFromWorld();
            mIsAddedToWorld = false;
            mTimer = 0;
        }
    } else {
        if (!mIsAddedToWorld) {
            body_set->setTransform(mTransform);
            body_set->addToWorld();
            mIsAddedToWorld = true;
            mTimer = 0;
        }
    }
}

}  // namespace uking::action
