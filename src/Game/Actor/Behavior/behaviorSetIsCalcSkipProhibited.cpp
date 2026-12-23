#include "Game/Actor/Behavior/behaviorSetIsCalcSkipProhibited.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SetIsCalcSkipProhibited::SetIsCalcSkipProhibited(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetIsCalcSkipProhibited::~SetIsCalcSkipProhibited() = default;

bool SetIsCalcSkipProhibited::init_(sead::Heap* heap) {
    return true;
}

void SetIsCalcSkipProhibited::enter() {
    if (auto* x = mActor->get598())
        x->_10.set(0x40);
}

void SetIsCalcSkipProhibited::calc() {}

void SetIsCalcSkipProhibited::leave() {
    if (auto* x = mActor->get598())
        x->_10.reset(0x40);
}

void SetIsCalcSkipProhibited::loadParams() {}

}  // namespace uking::behavior
