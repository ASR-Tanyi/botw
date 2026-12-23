#include "Game/Actor/Action/actionHorseRideViewWait.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

HorseRideViewWait::HorseRideViewWait(const InitArg& arg) : HorseRideBase(arg) {}

HorseRideViewWait::~HorseRideViewWait() = default;

bool HorseRideViewWait::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
    if (!mASName_s.isEmpty())
        setASAndSyncSecondSlot(mASName_s.cstr(), true);
    mFlags.set(Flag::Changeable);
}

void HorseRideViewWait::leave_() {
    HorseRideBase::leave_();
    ai::clearBoneControlLookAt(mActor);
}

void HorseRideViewWait::loadParams_() {
    HorseRideBase::loadParams_();
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseRideViewWait::calc_() {
    HorseRideBase::calc_();
    ai::setBoneControlLookAtPosWithOffset(mActor, *mTargetPos_d);
}

}  // namespace uking::action
