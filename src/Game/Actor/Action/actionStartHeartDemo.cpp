#include "Game/Actor/Action/actionStartHeartDemo.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

StartHeartDemo::StartHeartDemo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

StartHeartDemo::~StartHeartDemo() = default;

bool StartHeartDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void StartHeartDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsStarted = false;
}

void StartHeartDemo::leave_() {
    ksys::act::ai::Action::leave_();
}

void StartHeartDemo::loadParams_() {}

void StartHeartDemo::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mIsStarted) {
        if (!ui::isHeartGaugeDemoPlaying())
            setFinished();
        return;
    }

    ui::setHeartGaugeDisplayed(true);
    ui::startHeartGaugeLifeUpDemo();
    mIsStarted = true;
}

}  // namespace uking::action
