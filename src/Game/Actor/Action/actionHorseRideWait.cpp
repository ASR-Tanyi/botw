#include "Game/Actor/Action/actionHorseRideWait.h"
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

namespace uking::action {

HorseRideWait::HorseRideWait(const InitArg& arg) : HorseRideBase(arg) {}

HorseRideWait::~HorseRideWait() = default;

bool HorseRideWait::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideWait::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
    mFlags.set(Flag::Changeable);
    const s32 time = *mTime_s;
    const s32 time_rand = *mTimeRand_s;
    mTimer.reset(s32(time + sead::GlobalRandom::instance()->getU32(time_rand)));
    setASAndSyncSecondSlot("HorseWait", true);
}

void HorseRideWait::leave_() {
    HorseRideBase::leave_();
}

void HorseRideWait::loadParams_() {
    HorseRideBase::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void HorseRideWait::calc_() {
    HorseRideBase::calc_();
    if (*mTime_s <= 0)
        return;

    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
    else
        mTimer.update();
}

}  // namespace uking::action
