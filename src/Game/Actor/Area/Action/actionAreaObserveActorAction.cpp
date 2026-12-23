#include "Game/Actor/Area/Action/actionAreaObserveActorAction.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AreaObserveActorAction::AreaObserveActorAction(const InitArg& arg) : AreaActorObserve(arg) {}

AreaObserveActorAction::~AreaObserveActorAction() = default;

void AreaObserveActorAction::applyParams() {
    if (mActor)
        mActor->setFlag(ksys::act::Actor::ActorFlag::_1c, *mForceCalcInEvent_m);
}

void AreaObserveActorAction::loadMapUnitParams() {
    getMapUnitParam(&mActorName_m, "ActorName");
    getMapUnitParam(&mTargetUniqueName_m, "TargetUniqueName");
    getMapUnitParam(&mForceCalcInEvent_m, "ForceCalcInEvent");
    getMapUnitParam(&mIsMagneGrabbed_m, "IsMagneGrabbed");
    getMapUnitParam(&mIsStopFromStopTimer_m, "IsStopFromStopTimer");
    if (mActor)
        mActor->setFlag(ksys::act::Actor::ActorFlag::_1c, *mForceCalcInEvent_m);
}

}  // namespace uking::action
