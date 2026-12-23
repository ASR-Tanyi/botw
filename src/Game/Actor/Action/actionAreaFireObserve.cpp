#include "Game/Actor/Action/actionAreaFireObserve.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AreaFireObserve::AreaFireObserve(const InitArg& arg) : FireObserveBase(arg) {}

void AreaFireObserve::preObserve() {
    mIsFireObserved = false;
}

void AreaFireObserve::postObserve() {
    if (mIsFireObserved)
        mActor->emitBasicSigOn();
    else
        mActor->emitBasicSigOff();
}

}  // namespace uking::action
