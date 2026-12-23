#include "Game/Actor/Action/actionGuardianActionBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GuardianActionBase::GuardianActionBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GuardianActionBase::~GuardianActionBase() = default;

bool GuardianActionBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GuardianActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* controller = getGuardianMoveController())
        controller->setMoveDirCalc(this);
}

void GuardianActionBase::leave_() {
    if (auto* controller = getGuardianMoveController())
        controller->setMoveDirCalc(nullptr);
}

void GuardianActionBase::loadParams_() {}

void GuardianActionBase::calc_() {
    ksys::act::ai::Action::calc_();
}

act::Guardian* GuardianActionBase::getGuardian() const {
    return sead::DynamicCast<act::Guardian>(mActor);
}

act::Guardian* GuardianActionBase::getGuardianActor() const {
    return sead::DynamicCast<act::Guardian>(mActor);
}

}  // namespace uking::action
