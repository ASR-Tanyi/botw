#include "Game/Actor/Action/actionOpenPorch.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

OpenPorch::OpenPorch(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenPorch::~OpenPorch() = default;

bool OpenPorch::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenPorch::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsOpened = false;
    mIsOpenRequested = false;
}

void OpenPorch::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenPorch::loadParams_() {
    getDynamicParam(&mRockCategory_d, "RockCategory");
}

void OpenPorch::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mIsOpened) {
        if (!ui::isPauseMenuScreenNotClosed())
            setFinished();
        return;
    }

    if (mIsOpenRequested) {
        if (ui::isPauseMenuScreenNotClosed())
            mIsOpened = true;
        return;
    }

    if (*mRockCategory_d == -1)
        ui::openPorchWithCategory(0);
    else
        ui::openPorchWithStockType(*mRockCategory_d);
    mIsOpenRequested = true;
}

}  // namespace uking::action
