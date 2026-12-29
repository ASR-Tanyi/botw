#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace ksys::map {

class Object;

/// Combines the signals of the objects that are linked to it.
// TODO: incomplete
class LinkTag : public act::BaseProc {
    SEAD_RTTI_OVERRIDE(LinkTag, act::BaseProc)
public:
    explicit LinkTag(const CreateArg& arg);

    // 0x0000007100d39120
    void trigger();
    // 0x0000007100d39420
    bool isTriggered(bool a1) const;

    bool isFlag8On() const { return mFlags.isOnBit(3); }
    Object* getMapObject() const { return mMapObject; }

private:
    /* 0x180 */ act::BaseProcJobHandlerT<LinkTag> mJobHandler;
    /* 0x1d0 */ void* _1d0;
    u8 _1d8[0x1e0 - 0x1d8];
    /* 0x1e0 */ sead::BitFlag16 mFlags;
    u8 _1e2[0x208 - 0x1e2];
    /* 0x208 */ Object* mMapObject;
};
KSYS_CHECK_SIZE_NX150(LinkTag, 0x210);

}  // namespace ksys::map
