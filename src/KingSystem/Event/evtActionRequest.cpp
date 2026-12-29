#include "KingSystem/Event/evtActionRequest.h"

namespace ksys::evt {

void ActionRequest::onFailure() {
    switch (mState) {
    case 1:
        mState = 7;
        break;
    case 2:
        mState = 8;
        break;
    default:
        mState = 0;
        _af4 = false;
        _af5 = false;
        break;
    }
}

}  // namespace ksys::evt
