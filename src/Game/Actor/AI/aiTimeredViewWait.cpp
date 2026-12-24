#include "Game/Actor/AI/aiTimeredViewWait.h"
#include <random/seadGlobalRandom.h>

namespace uking::ai {

TimeredViewWait::TimeredViewWait(const InitArg& arg) : ViewWait(arg) {}

bool TimeredViewWait::init_(sead::Heap* heap) {
    return ViewWait::init_(heap);
}

void TimeredViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    ViewWait::enter_(params);
    const s32& time = *mTime_s;
    const s32& time_rand = *mTimeRand_s;
    mTimer.value = time + sead::GlobalRandom::instance()->getS32Range(0, time_rand);
}

void TimeredViewWait::leave_() {
    ViewWait::leave_();
}

void TimeredViewWait::calc_() {
    ViewWait::calc_();
    mTimer.update();
    if (mTimer.value <= 0.0f && isChangeable())
        setFinished();
}

void TimeredViewWait::loadParams_() {
    ViewWait::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

}  // namespace uking::ai
