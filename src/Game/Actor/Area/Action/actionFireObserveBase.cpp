#include "Game/Actor/Area/Action/actionFireObserveBase.h"

namespace uking::action {

FireObserveBase::FireObserveBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), act::ChemicalElementObserver(this) {}

void FireObserveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    enterAndResetContactLayersSent();
}

void FireObserveBase::calc_() {
    act::ChemicalElementObserver::calc();
}

bool FireObserveBase::handleMessage_(const ksys::Message& message) {
    return act::ChemicalElementObserver::handleMessage(message);
}

}  // namespace uking::action
