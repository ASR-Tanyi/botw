#include "Game/Actor/Action/actionOpenMessageDialog.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

OpenMessageDialog::OpenMessageDialog(const InitArg& arg) : OpenMessageDialogBase(arg) {}

OpenMessageDialog::~OpenMessageDialog() = default;

bool OpenMessageDialog::init_(sead::Heap* heap) {
    return OpenMessageDialogBase::init_(heap);
}

void OpenMessageDialog::enter_(ksys::act::ai::InlineParamPack* params) {
    OpenMessageDialogBase::enter_(params);
}

void OpenMessageDialog::leave_() {
    OpenMessageDialogBase::leave_();
}

void OpenMessageDialog::playTalkAS(const sead::SafeString& as_name) {
    if (auto* as_list = mActor->getASList())
        as_list->sub_710115BC28(as_name, -1.0f);
}

void OpenMessageDialog::loadParams_() {
    OpenMessageDialogBase::loadParams_();
    getDynamicParam(&mASName_d, "ASName");
}

void OpenMessageDialog::calc_() {
    OpenMessageDialogBase::calc_();
}

const char* OpenMessageDialog::getASName() const {
    return mASName_d.cstr();
}

}  // namespace uking::action
