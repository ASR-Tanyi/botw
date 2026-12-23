#include "Game/Actor/Action/actionWaitBase.h"
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

namespace uking::action {

WaitBase::WaitBase(const InitArg& arg) : StopBase(arg) {}

void WaitBase::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    s32 time = *mTime_s;
    const s32 time_rand = *mTimeRand_s;
    time += sead::GlobalRandom::instance()->getU32(time_rand);
    mTimer.reset(time);
    mFlags.set(Flag::Changeable);
}

void WaitBase::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void WaitBase::calc_() {
    StopBase::calc_();
    if (*mTime_s <= 0)
        return;

    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
    else
        mTimer.update();
}

}  // namespace uking::action
