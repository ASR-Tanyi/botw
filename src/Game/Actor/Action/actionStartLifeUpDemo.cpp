#include "Game/Actor/Action/actionStartLifeUpDemo.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

StartLifeUpDemo::StartLifeUpDemo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

StartLifeUpDemo::~StartLifeUpDemo() = default;

bool StartLifeUpDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void StartLifeUpDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsStarted = false;
}

void StartLifeUpDemo::loadParams_() {}

void StartLifeUpDemo::calc_() {
    if (mIsStarted) {
        ui::startHeartGaugeLifeUpDemo();
        ui::startMainScreen3DLifeUpDemoMaybe();
        setFinished();
        return;
    }

    ui::setHeartGaugeDisplayed(true);
    mIsStarted = true;
}

}  // namespace uking::action
