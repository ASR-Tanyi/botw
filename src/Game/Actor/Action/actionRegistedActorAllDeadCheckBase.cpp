#include "Game/Actor/Action/actionRegistedActorAllDeadCheckBase.h"

namespace uking::action {

RegistedActorAllDeadCheckBase::RegistedActorAllDeadCheckBase(const InitArg& arg)
    : RegistedActorSetActionBase(arg) {}

RegistedActorAllDeadCheckBase::~RegistedActorAllDeadCheckBase() = default;

bool RegistedActorAllDeadCheckBase::init_(sead::Heap* heap) {
    if (!RegistedActorSetActionBase::init_(heap))
        return false;

    _408 = false;
    return true;
}

void RegistedActorAllDeadCheckBase::enter_(ksys::act::ai::InlineParamPack* params) {
    RegistedActorSetActionBase::enter_(params);
}

void RegistedActorAllDeadCheckBase::leave_() {
    RegistedActorSetActionBase::leave_();
}

void RegistedActorAllDeadCheckBase::loadParams_() {
    RegistedActorSetActionBase::loadParams_();
}

void RegistedActorAllDeadCheckBase::calc_() {
    RegistedActorSetActionBase::calc_();
}

}  // namespace uking::action
