#include "Game/Actor/Action/actionDownloadAlbum.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

DownloadAlbum::DownloadAlbum(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DownloadAlbum::~DownloadAlbum() = default;

bool DownloadAlbum::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DownloadAlbum::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = 0;
    ui::notifyItemDownloadEndMaybe();
}

void DownloadAlbum::leave_() {
    ksys::act::ai::Action::leave_();
}

void DownloadAlbum::loadParams_() {}

void DownloadAlbum::calc_() {
    if (ui::isAlbumDownloadDone())
        setFinished();

    switch (mState) {
    case 0:
        ++mState;
        break;
    case 1:
        ui::startAlbumDownload();
        ++mState;
        break;
    }
}

}  // namespace uking::action
