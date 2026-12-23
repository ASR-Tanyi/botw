#include "Game/Actor/Action/actionDownloadShiekSensor.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

DownloadShiekSensor::DownloadShiekSensor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DownloadShiekSensor::~DownloadShiekSensor() = default;

bool DownloadShiekSensor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DownloadShiekSensor::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = 0;
}

void DownloadShiekSensor::leave_() {
    ksys::act::ai::Action::leave_();
}

void DownloadShiekSensor::loadParams_() {}

void DownloadShiekSensor::calc_() {
    if (mState == 1 && ui::isAppMapShiekSensorDownloadDone(false))
        setFinished();

    if (mState == 0) {
        ui::startShiekSensorDownload();
        ++mState;
    }
}

}  // namespace uking::action
