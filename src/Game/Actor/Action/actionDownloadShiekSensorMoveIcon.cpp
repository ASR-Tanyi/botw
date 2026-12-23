#include "Game/Actor/Action/actionDownloadShiekSensorMoveIcon.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

DownloadShiekSensorMoveIcon::DownloadShiekSensorMoveIcon(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DownloadShiekSensorMoveIcon::~DownloadShiekSensorMoveIcon() = default;

bool DownloadShiekSensorMoveIcon::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DownloadShiekSensorMoveIcon::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = 0;
}

void DownloadShiekSensorMoveIcon::leave_() {
    ksys::act::ai::Action::leave_();
}

void DownloadShiekSensorMoveIcon::loadParams_() {}

void DownloadShiekSensorMoveIcon::calc_() {
    if (mState == 1 && ui::isAppMapShiekSensorDownloadDone(true))
        setFinished();

    if (mState == 0) {
        ui::startShiekSensorMoveIconDownload();
        ++mState;
    }
}

}  // namespace uking::action
