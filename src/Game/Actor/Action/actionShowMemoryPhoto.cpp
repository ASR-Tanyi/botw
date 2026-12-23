#include "Game/Actor/Action/actionShowMemoryPhoto.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

ShowMemoryPhoto::ShowMemoryPhoto(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ShowMemoryPhoto::~ShowMemoryPhoto() = default;

bool ShowMemoryPhoto::oneShot_() {
    if (mPhotoNo_d)
        ui::showMemoryPhoto(*mPhotoNo_d);
    return true;
}

bool ShowMemoryPhoto::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ShowMemoryPhoto::loadParams_() {
    getDynamicParam(&mPhotoNo_d, "PhotoNo");
}

}  // namespace uking::action
