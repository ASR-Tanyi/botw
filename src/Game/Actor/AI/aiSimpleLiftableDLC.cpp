#include "Game/Actor/AI/aiSimpleLiftableDLC.h"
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

SimpleLiftableDLC::SimpleLiftableDLC(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SimpleLiftableDLC::~SimpleLiftableDLC() = default;

bool SimpleLiftableDLC::init_(sead::Heap* heap) {
    mGrabReceiver.reset();
    mLiftedReceiver.reset();
    return true;
}

void SimpleLiftableDLC::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::disableAttClient(mActor, "Grab");
    mIsLiftable = false;
    mLiftedReceiver.reset();
    changeToCarryStateChild();
}

inline void SimpleLiftableDLC::changeToCarriedChild() {
    auto* actor = mActor;
    if (auto* physics = actor->getPhysics())
        physics->resetMotionTypes();
    ksys::act::disableAllAttClients(actor);
    mGrabReceiver.reset();
    changeChild("所持");
}

void SimpleLiftableDLC::changeToCarryStateChild() {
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

void SimpleLiftableDLC::calc_() {
    updateGrabAttClient();

    if (mIsLiftable) {
        auto* actor = mActor;
        if (isCurrentChild("通常") && (isBeingCarried(actor) || mGrabReceiver.isReceived())) {
            changeToCarriedChild();
            return;
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeChild("通常");
}

bool SimpleLiftableDLC::handleMessage_(const ksys::Message* message) {
    auto* actor = mActor;
    if (mIsLiftable && isCurrentChild("通常")) {
        if (isBeingCarried(actor) || mGrabReceiver.isReceived())
            return false;
        if (mGrabReceiver.receive(*message)) {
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

void SimpleLiftableDLC::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SimpleLiftableDLC::loadParams_() {
    getStaticParam(&mScaleToLiftUp_s, "ScaleToLiftUp");
}

}  // namespace uking::ai
