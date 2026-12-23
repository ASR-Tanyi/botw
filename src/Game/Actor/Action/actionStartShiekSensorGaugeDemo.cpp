#include "Game/Actor/Action/actionStartShiekSensorGaugeDemo.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

StartShiekSensorGaugeDemo::StartShiekSensorGaugeDemo(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

StartShiekSensorGaugeDemo::~StartShiekSensorGaugeDemo() = default;

bool StartShiekSensorGaugeDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void StartShiekSensorGaugeDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    mStep = 0;
}

void StartShiekSensorGaugeDemo::leave_() {
    ksys::act::ai::Action::leave_();
}

void StartShiekSensorGaugeDemo::loadParams_() {
    getDynamicParam(&mReactionNum_d, "ReactionNum");
}

void StartShiekSensorGaugeDemo::calc_() {
    if (mStep == 1 && !ui::isShiekSensorGaugeDemoPlaying())
        setFinished();

    if (mStep == 0) {
        ui::startShiekSensorGaugeDemo(*mReactionNum_d);
        ++mStep;
    }
}

}  // namespace uking::action
