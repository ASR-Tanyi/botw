#pragma once

#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

class ModelBoneAccessor;
class SupportBoneResource;

// TODO: incomplete
class SupportBoneWork : public sead::hostio::Node {
public:
    SupportBoneWork();
    virtual ~SupportBoneWork();

    // 0x0000007101226bb4
    bool init(ModelBoneAccessor* accessor, SupportBoneResource* resource, sead::Heap* heap);

private:
    u8 _8[0x58 - 0x8];
};
KSYS_CHECK_SIZE_NX150(SupportBoneWork, 0x58);

}  // namespace ksys::phys
