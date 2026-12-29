#include "Game/Actor/Action/actionAreaFireObserve.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmElementInstance.h"

namespace uking::action {

AreaFireObserve::AreaFireObserve(const InitArg& arg) : FireObserveBase(arg) {}

void AreaFireObserve::preObserve() {
    mIsFireObserved = false;
}

bool AreaFireObserve::observeElement(ksys::chm::ElementInstance* element) {
    if (!element || !element->getConfig() || element->getType() != ksys::chm::ElementType::Fire ||
        element->getFireLevel() == 0) {
        return false;
    }

    mIsFireObserved = true;
    return true;
}

void AreaFireObserve::postObserve() {
    if (mIsFireObserved)
        mActor->emitBasicSigOn();
    else
        mActor->emitBasicSigOff();
}

}  // namespace uking::action
