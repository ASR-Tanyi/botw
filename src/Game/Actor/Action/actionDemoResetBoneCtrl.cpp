#include "Game/Actor/Action/actionDemoResetBoneCtrl.h"
#include "Game/Actor/actBoneControlUtil.h"
#include "KingSystem/ActorSystem/actBoneControl.h"

namespace uking::action {

DemoResetBoneCtrl::DemoResetBoneCtrl(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoResetBoneCtrl::~DemoResetBoneCtrl() = default;

bool DemoResetBoneCtrl::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DemoResetBoneCtrl::oneShot_() {
    auto* control = act::getBoneControlImpl(mActor);
    if (!control)
        return false;
    switch (*mResetTarget_d) {
    case 0:
        control->reset();
        break;
    case 1:
        control->getSpine().reset();
        break;
    case 2:
        control->getEyeball().reset();
        break;
    default:
        break;
    }
    return true;
}

void DemoResetBoneCtrl::loadParams_() {
    getDynamicParam(&mResetTarget_d, "ResetTarget");
}

}  // namespace uking::action
