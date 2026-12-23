#include "Game/Actor/Action/actionHorseRideSearch.h"
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

HorseRideSearch::HorseRideSearch(const InitArg& arg) : HorseRideBase(arg) {}

HorseRideSearch::~HorseRideSearch() = default;

bool HorseRideSearch::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideSearch::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
    mTimer.reset(5.0f);
    setASAndSyncSecondSlot("HorseSearch", true);
    mFlags.reset(Flag::Changeable);
    if (auto* horse = ai::getRideHorseActor(mActor))
        mMessageSender.sendMessageToActor(horse, true);
}

void HorseRideSearch::leave_() {
    HorseRideBase::leave_();
}

void HorseRideSearch::loadParams_() {
    HorseRideBase::loadParams_();
}

bool HorseRideSearch::isFinished() const {
    return isFinishedParamAS();
}

void HorseRideSearch::calc_() {
    HorseRideBase::calc_();
    if (mTimer.value <= sead::Mathf::epsilon())
        mFlags.set(Flag::Changeable);
    else
        mTimer.update();
}

}  // namespace uking::action
