#include "Game/Actor/Action/actionMoveByAnimeDriven.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

MoveByAnimeDriven::MoveByAnimeDriven(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MoveByAnimeDriven::~MoveByAnimeDriven() = default;

bool MoveByAnimeDriven::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MoveByAnimeDriven::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void MoveByAnimeDriven::leave_() {
    if (mIsAnimDrivenMotionActive) {
        mIsAnimDrivenMotionActive = false;
        mActor->getASList()->stopAnimDrivenMotionMaybe();
    }
}

void MoveByAnimeDriven::applyAnimDrivenMotion() {
    auto* as_list = mActor->getASList();
    auto* controller = mActor->getCharacterController();
    if (as_list && controller)
        act::applyAnimDrivenMotionToCharacterControllerScaled(as_list, controller, 1.0f);
}

void MoveByAnimeDriven::loadParams_() {
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getStaticParam(&mTargetBoneName_s, "TargetBoneName");
}

void MoveByAnimeDriven::calc_() {
    ksys::act::ai::Action::calc_();
}

const char* MoveByAnimeDriven::getASName() const {
    return mASKeyName_s.cstr();
}

}  // namespace uking::action
