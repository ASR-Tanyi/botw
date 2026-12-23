#include "Game/Actor/Action/actionTeleportForceApperPosition.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::action {

TeleportForceApperPosition::TeleportForceApperPosition(const InitArg& arg) : TeleportBase(arg) {}

TeleportForceApperPosition::~TeleportForceApperPosition() = default;

bool TeleportForceApperPosition::init_(sead::Heap* heap) {
    return TeleportBase::init_(heap);
}

void TeleportForceApperPosition::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mHideEffectName_s.isEmpty() &&
        mActor->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::_20)) {
        ksys::xlink::xlinkSearchAndEmit(mActor, mHideEffectName_s.cstr(),
                                        ksys::xlink::LinkType::Both, nullptr);
    }
    TeleportBase::enter_(params);
    mArriveTimer.reset(*mArriveAtTargetTimeOut_s);
    mIsWaitingForArrival = false;
}

bool TeleportForceApperPosition::isFinished() const {
    return TeleportBase::isFinished() && !mIsWaitingForArrival;
}

const sead::Vector3f& TeleportForceApperPosition::getTeleportPos() const {
    return *mAppearPosition_d;
}

const sead::Vector3f& TeleportForceApperPosition::getTargetPos() const {
    return *mAppearPosition_d;
}

void TeleportForceApperPosition::leave_() {
    TeleportBase::leave_();
}

void TeleportForceApperPosition::loadParams_() {
    TeleportBase::loadParams_();
    getStaticParam(&mArriveAtTargetTimeOut_s, "ArriveAtTargetTimeOut");
    getStaticParam(&mArriveAtTargetRange_s, "ArriveAtTargetRange");
    getStaticParam(&mIsArriveAtTarget_s, "IsArriveAtTarget");
    getStaticParam(&mHideEffectName_s, "HideEffectName");
    getDynamicParam(&mAppearPosition_d, "AppearPosition");
}

void TeleportForceApperPosition::calc_() {
    TeleportBase::calc_();
}

}  // namespace uking::action
