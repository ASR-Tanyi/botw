#include "Game/Actor/Area/Action/actionAreaActionBase.h"

namespace uking::action {

AreaActionBase::AreaActionBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), act::ActorObserver(this) {}

void AreaActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    enterAndResetContactLayersSent();
}

void AreaActionBase::calc_() {
    act::ActorObserver::calc();
}

bool AreaActionBase::handleMessage_(const ksys::Message& message) {
    return act::ActorObserver::handleMessage(message);
}

}  // namespace uking::action
