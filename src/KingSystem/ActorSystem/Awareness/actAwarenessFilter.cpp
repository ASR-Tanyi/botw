#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"

namespace ksys::act {

AwarenessFilter::~AwarenessFilter() {
    if (mInstance)
        mInstance->removeFilter(this);
}

}  // namespace ksys::act
