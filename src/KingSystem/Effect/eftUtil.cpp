#include "KingSystem/Effect/eftUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace ksys::eft {

// NON_MATCHING: the empty handle is copied as a whole
xlink2::HandleELink searchAndEmitELink(act::Actor* actor, const char* name) {
    static xlink2::HandleELink sEmptyHandle{nullptr, 0};

    if (actor && actor->getXLink() && actor->getXLink()->getELink())
        return actor->getXLink()->getELink()->searchAndEmit(name);
    return {sEmptyHandle.getEvent(), sEmptyHandle.getCreateId()};
}

}  // namespace ksys::eft
