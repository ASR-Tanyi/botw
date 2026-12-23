#include "Game/Actor/Action/actionGetUpMoveAnmDriven.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GetUpMoveAnmDriven::GetUpMoveAnmDriven(const InitArg& arg) : GetUp(arg) {}

GetUpMoveAnmDriven::~GetUpMoveAnmDriven() = default;

bool GetUpMoveAnmDriven::init_(sead::Heap* heap) {
    return GetUp::init_(heap);
}

void GetUpMoveAnmDriven::enter_(ksys::act::ai::InlineParamPack* params) {
    GetUp::enter_(params);
}

void GetUpMoveAnmDriven::leave_() {
    GetUp::leave_();
}

void GetUpMoveAnmDriven::loadParams_() {
    GetUp::loadParams_();
    getStaticParam(&mTargetBoneName_s, "TargetBoneName");
}

void GetUpMoveAnmDriven::calc_() {
    GetUp::calc_();
    auto* as_list = mActor->getASList();
    auto* controller = mActor->getCharacterController();
    if (!as_list || !controller) {
        setFailed();
        return;
    }
    act::applyAnimDrivenSpeedToCharacterController(as_list, controller, 1.0f);
}

}  // namespace uking::action
