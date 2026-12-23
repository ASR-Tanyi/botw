#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::act {

class ListenerListMaybe;
class ListenerNodeMaybe;

void removeNodeFromList(ListenerListMaybe* list, ListenerNodeMaybe* node);

/// A callback that is stored in an intrusive list.
class ListenerNodeMaybe {
    SEAD_RTTI_BASE(ListenerNodeMaybe)
public:
    virtual ~ListenerNodeMaybe() {
        if (mList)
            removeNodeFromList(mList, this);
    }
    virtual void call(ksys::act::Actor* actor) = 0;

private:
    ListenerNodeMaybe* mPrev = nullptr;
    ListenerNodeMaybe* mNext = nullptr;
    ListenerListMaybe* mList = nullptr;
};
KSYS_CHECK_SIZE_NX150(ListenerNodeMaybe, 0x20);

}  // namespace uking::act
