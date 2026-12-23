#include "Game/Actor/Behavior/behaviorDisableSkipCalcCloth.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

DisableSkipCalcCloth::DisableSkipCalcCloth(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DisableSkipCalcCloth::~DisableSkipCalcCloth() = default;

bool DisableSkipCalcCloth::init_(sead::Heap* heap) {
    return true;
}

void DisableSkipCalcCloth::enter() {
    if (auto* x = mActor->get598())
        x->_10.set(2);
}

void DisableSkipCalcCloth::calc() {}

void DisableSkipCalcCloth::leave() {
    if (auto* x = mActor->get598())
        x->_10.reset(2);
}

void DisableSkipCalcCloth::loadParams() {}

}  // namespace uking::behavior
