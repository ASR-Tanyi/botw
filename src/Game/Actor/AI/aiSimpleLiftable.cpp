#include "Game/Actor/AI/aiSimpleLiftable.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

static inline bool isBeingCarried(ksys::act::Actor* actor) {
    return actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_40000000);
}

SimpleLiftable::SimpleLiftable(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void SimpleLiftable::enter_(ksys::act::ai::InlineParamPack* params) {
    resetLiftState();
    changeToInitialChild();
}

void SimpleLiftable::resetLiftState() {
    mLiftedReceiver.reset();
}

inline void SimpleLiftable::changeToCarriedChild() {
    auto* actor = mActor;
    if (auto* physics = actor->getPhysics())
        physics->resetMotionTypes();
    ksys::act::disableAllAttClients(actor);
    mGrabReceiver.reset();
    changeChild("所持");
}

void SimpleLiftable::changeToInitialChild() {
    auto* actor = mActor;
    auto* parent = sead::DynamicCast<ksys::act::Actor>(actor->getConnectedCalcParent());
    if (parent && isBeingCarried(actor)) {
        changeToCarriedChild();
        return;
    }

    const auto create_type = actor->getRootAi()->getI();
    if (create_type == 2) {
        changeChild("投擲生成");
        return;
    }

    if (parent && create_type != 5 && isCarried(actor)) {
        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_40000000);
        changeToCarriedChild();
        return;
    }

    if (!actor->getMapObject()) {
        if (auto* body = actor->getMainBody())
            body->changeMotionType(ksys::phys::MotionType::Dynamic);
    }
    changeChild("通常");
}

void SimpleLiftable::changeToNormalChild() {
    changeChild("通常");
}

void SimpleLiftable::calc_() {
    auto* actor = mActor;
    if (isNormalState() && (isBeingCarried(actor) || mGrabReceiver.isReceived())) {
        changeToCarriedChild();
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("所持"))
            isCurrentChild("投擲生成");
        changeChild("通常");
    }
}

bool SimpleLiftable::isNormalState() {
    return isCurrentChild("通常");
}

bool SimpleLiftable::handleMessage_(const ksys::Message* message) {
    auto* actor = mActor;
    if (isNormalState()) {
        if (isBeingCarried(actor) || mGrabReceiver.isReceived())
            return false;
        if (mGrabReceiver.receive(*message)) {
            onGrabbed();
            act::attachToLinkedActorAndResetCarriedState(&mGrabReceiver, actor);
            return true;
        }
    }

    if (isBeingCarried(actor) || mGrabReceiver.isReceived() || mLiftedReceiver.isReceived())
        return false;
    if (actor->getConnectedCalcParent())
        return false;
    return mLiftedReceiver.receive(*message);
}

}  // namespace uking::ai
