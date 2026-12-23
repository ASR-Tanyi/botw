#include "Game/Actor/Action/actionOpenPouchAddStockNum.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

OpenPouchAddStockNum::OpenPouchAddStockNum(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenPouchAddStockNum::~OpenPouchAddStockNum() = default;

bool OpenPouchAddStockNum::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenPouchAddStockNum::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsOpened = false;
    mIsOpenRequested = false;
}

void OpenPouchAddStockNum::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenPouchAddStockNum::loadParams_() {
    getDynamicParam(&mType_d, "Type");
}

void OpenPouchAddStockNum::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mIsOpenRequested) {
        if (ui::isPauseMenuScreenNotClosed()) {
            mIsOpened = true;
            mIsOpenRequested = false;
        }
        return;
    }

    if (mIsOpened) {
        if (ui::canOpenPouchAddStockNum()) {
            setFinished();
            mFlags.set(Flag::Changeable);
        }
        return;
    }

    s32 stock_type = 0;
    if (*mType_d == 1)
        stock_type = 1;
    else if (*mType_d == 2)
        stock_type = 2;
    ui::openPouchAddStockNum(stock_type);
    mIsOpenRequested = true;
}

}  // namespace uking::action
