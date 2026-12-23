#include "Game/Actor/Behavior/behaviorEyeBlink.h"

namespace uking::behavior {

EyeBlink::EyeBlink(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

EyeBlink::~EyeBlink() = default;

// FIXME: implement
bool EyeBlink::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void EyeBlink::enter() {}

// FIXME: implement
void EyeBlink::calc() {}

// FIXME: implement
void EyeBlink::leave() {}

void EyeBlink::loadParams() {
    getStaticParam(&mTimerMin_s, "TimerMin");
    getStaticParam(&mTimerMax_s, "TimerMax");
    getStaticParam(&mBlinkCount_s, "BlinkCount");
    getStaticParam(&mLeftEyeLidName_s, "LeftEyeLidName");
    getStaticParam(&mRightEyeLidName_s, "RightEyeLidName");
    getStaticParam(&mCloseOffset_s, "CloseOffset");
}

}  // namespace uking::behavior
