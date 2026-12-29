#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtEventResource.h"

namespace ksys::evt {

void EventFlow::setState4() {
    mState = State::_4;
    _c = 0;
}

void EventFlow::setState3() {
    mState = State::_3;
    _c = 0;
}

bool EventFlow::loadEventResource(bool x) {
    return mResource ? mResource->load(x) : true;
}

}  // namespace ksys::evt
