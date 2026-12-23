#include "Game/Actor/Action/actionDownloadPictureBook.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

DownloadPictureBook::DownloadPictureBook(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DownloadPictureBook::~DownloadPictureBook() = default;

bool DownloadPictureBook::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DownloadPictureBook::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = 0;
    ui::notifyItemDownloadEndMaybe();
}

void DownloadPictureBook::leave_() {
    ksys::act::ai::Action::leave_();
}

void DownloadPictureBook::loadParams_() {}

void DownloadPictureBook::calc_() {
    if (mState == 2 && ui::isPictureBookDownloadDone())
        setFinished();

    switch (mState) {
    case 0:
        ++mState;
        break;
    case 1:
        ui::startPictureBookDownload();
        ++mState;
        break;
    }
}

}  // namespace uking::action
