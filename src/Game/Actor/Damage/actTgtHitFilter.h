#pragma once

#include <basis/seadTypes.h>
#include <container/seadTList.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::act {

/// Decides which hits on the target bodies of an actor are ignored.
class TgtHitFilter : public sead::TListNode<TgtHitFilter*> {
public:
    TgtHitFilter() : sead::TListNode<TgtHitFilter*>(this) {}

    struct HitInfoMaybe {
        u8 _0[0x18];
        u8 type_flags;
    };

    // FIXME: figure out the other parameters
    virtual bool shouldIgnoreHit(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6,
                                 const HitInfoMaybe& info) = 0;
};
KSYS_CHECK_SIZE_NX150(TgtHitFilter, 0x28);

void addTgtHitFilter(ksys::act::Actor* actor, TgtHitFilter* filter);
void removeTgtHitFilter(ksys::act::Actor* actor, TgtHitFilter* filter);

}  // namespace uking::act
